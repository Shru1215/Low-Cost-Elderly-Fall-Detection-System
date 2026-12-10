#include <Wire.h>
#include <math.h>
#include <TinyGPSPlus.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// WiFi and Telegram
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* botToken = "YOUR_TELEGRAM_BOT_TOKEN";
const char* chatID = "YOUR_TELEGRAM_CHAT_ID";

// MPU6050
#define MPU_ADDR 0x68

const float AX_OFFSET = -0.17478;
const float AY_OFFSET =  0.02002;
const float AZ_OFFSET =  0.00207;

const float GX_OFFSET =  0.23524;
const float GY_OFFSET =  1.34890;
const float GZ_OFFSET = -0.10280;

// Sampling: 50 Hz
const unsigned long SAMPLE_INTERVAL = 20000;
unsigned long lastSample = 0;

// Display interval: 5 seconds
const unsigned long DISPLAY_SAMPLES = 250;

// Improved EMFFD thresholds - unchanged
const float ACC_THRESHOLD = 1.15f;
const float ANGLE_THRESHOLD = 40.0f;
const float STABILITY_THRESHOLD = 0.020f;
const float GYRO_THRESHOLD = 20.0f;

const int BUFFER_SIZE = 256;

struct SensorData {
  float ax, ay, az;
  float gx, gy, gz;
  float accMag;
};

SensorData buffer[BUFFER_SIZE];
unsigned long sampleCount = 0;

bool fallDetectedInInterval = false;

// GPS
TinyGPSPlus gps;
HardwareSerial gpsSerial(2);

// Alert management
struct FallAlert {
  bool hasGPS;
  double latitude;
  double longitude;
};

QueueHandle_t alertQueue;

bool alertArmed = true;
unsigned long lastFallTime = 0;
const unsigned long REARM_TIME = 10000;

// MPU6050 functions
void writeRegister(byte reg, byte value) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

int16_t read16() {
  uint8_t highByte = Wire.read();
  uint8_t lowByte = Wire.read();

  return (int16_t)((highByte << 8) | lowByte);
}

bool readSensor(int16_t &ax, int16_t &ay, int16_t &az,
                int16_t &gx, int16_t &gy, int16_t &gz) {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0)
    return false;

  if (Wire.requestFrom(MPU_ADDR, 14) != 14)
    return false;

  ax = read16();
  ay = read16();
  az = read16();

  read16();

  gx = read16();
  gy = read16();
  gz = read16();

  return true;
}

SensorData getSample(unsigned long index) {
  return buffer[index % BUFFER_SIZE];
}

// Mean acceleration
void meanAcceleration(
    unsigned long start,
    unsigned long end,
    float &x, float &y, float &z) {

  x = 0;
  y = 0;
  z = 0;

  for (unsigned long j = start; j < end; j++) {

    SensorData s = getSample(j);

    x += s.ax;
    y += s.ay;
    z += s.az;
  }

  float count = end - start;

  x /= count;
  y /= count;
  z /= count;
}

// Orientation change
float orientationAngle(unsigned long i) {

  float ax1, ay1, az1;
  float ax2, ay2, az2;

  meanAcceleration(i - 25, i,
                   ax1, ay1, az1);

  meanAcceleration(i + 25, i + 50,
                   ax2, ay2, az2);

  float dot = ax1 * ax2 +
              ay1 * ay2 +
              az1 * az2;

  float mag1 = sqrtf(
    ax1 * ax1 +
    ay1 * ay1 +
    az1 * az1
  );

  float mag2 = sqrtf(
    ax2 * ax2 +
    ay2 * ay2 +
    az2 * az2
  );

  if (mag1 < 0.001f || mag2 < 0.001f)
    return 0;

  float cosine = dot / (mag1 * mag2);

  cosine = constrain(cosine, -1.0f, 1.0f);

  return acosf(cosine) * 180.0f / PI;
}

// Post-impact stability
float calculateStability(unsigned long i) {

  float sum = 0;
  float sumSq = 0;

  for (unsigned long j = i + 100;
       j < i + 125; j++) {

    float value = getSample(j).accMag;

    sum += value;
    sumSq += value * value;
  }

  float mean = sum / 25.0f;

  float variance =
    sumSq / 25.0f - mean * mean;

  if (variance < 0)
    variance = 0;

  return sqrtf(variance);
}

// Gyroscope peak magnitude
float gyroPeak(unsigned long i) {

  float peak = 0;

  for (unsigned long j = i - 10;
       j <= i + 10; j++) {

    SensorData s = getSample(j);

    float gyroMag = sqrtf(
      s.gx * s.gx +
      s.gy * s.gy +
      s.gz * s.gz
    );

    if (gyroMag > peak)
      peak = gyroMag;
  }

  return peak;
}

// Improved EMFFD fall decision - unchanged
bool detectFall(unsigned long i) {

  SensorData impact = getSample(i);

  if (impact.accMag < ACC_THRESHOLD)
    return false;

  float angle = orientationAngle(i);

  if (angle < ANGLE_THRESHOLD)
    return false;

  float stability = calculateStability(i);

  if (stability >= STABILITY_THRESHOLD)
    return false;

  float gyro = gyroPeak(i);

  if (gyro < GYRO_THRESHOLD)
    return false;

  return true;
}

// Encode text for Telegram
String urlEncode(String text) {

  String encoded = "";

  for (unsigned int i = 0; i < text.length(); i++) {

    unsigned char c = text[i];

    if (isalnum(c) || c == '-' ||
        c == '_' || c == '.' || c == '~') {

      encoded += (char)c;

    } else {

      char hex[4];
      sprintf(hex, "%%%02X", c);
      encoded += hex;
    }
  }

  return encoded;
}

// Send fall alert
bool sendTelegramAlert(FallAlert alert) {

  if (WiFi.status() != WL_CONNECTED)
    return false;

  String message = "FALL DETECTED!\n";
  message += "Elderly person may have fallen.\n";
  message += "Please check immediately.\n\n";

  if (alert.hasGPS) {

    message += "GPS Location:\n";
    message += "Latitude: ";
    message += String(alert.latitude, 6);

    message += "\nLongitude: ";
    message += String(alert.longitude, 6);

    message += "\nGoogle Maps:\n";
    message += "https://www.google.com/maps?q=";
    message += String(alert.latitude, 6);
    message += ",";
    message += String(alert.longitude, 6);

  } else {

    message += "GPS location unavailable.";
  }

  WiFiClientSecure client;
  client.setInsecure(); // Testing only

  HTTPClient https;
  https.setTimeout(5000);

  String url = "https://api.telegram.org/bot";
  url += botToken;
  url += "/sendMessage";

  if (!https.begin(client, url))
    return false;

  https.addHeader(
    "Content-Type",
    "application/x-www-form-urlencoded"
  );

  String data = "chat_id=" + String(chatID);
  data += "&text=" + urlEncode(message);

  int httpCode = https.POST(data);

  bool success = false;

  if (httpCode == 200) {

    String response = https.getString();
    success = response.indexOf("\"ok\":true") >= 0;
  }

  https.end();

  return success;
}

// Separate task for WiFi and Telegram
void telegramTask(void *parameter) {

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  FallAlert alert;

  for (;;) {

    if (WiFi.status() != WL_CONNECTED) {
      WiFi.reconnect();
    }

    if (xQueueReceive(
          alertQueue, &alert,
          pdMS_TO_TICKS(1000)) == pdTRUE) {

      bool sent = false;

      // Retry a few times
      for (int attempt = 0; attempt < 3; attempt++) {

        if (WiFi.status() == WL_CONNECTED) {
          sent = sendTelegramAlert(alert);
        }

        if (sent)
          break;

        vTaskDelay(pdMS_TO_TICKS(3000));
      }

      if (sent) {
        Serial.println("Telegram FALL alert sent!");
      } else {
        Serial.println("Telegram FALL alert failed!");
      }
    }

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

// Setup
void setup() {

  Serial.begin(115200);

  Wire.begin(21, 22);
  Wire.setClock(400000);

  writeRegister(0x6B, 0x00);
  writeRegister(0x1C, 0x18);
  writeRegister(0x1B, 0x18);

  gpsSerial.begin(9600, SERIAL_8N1, 16, -1);

  alertQueue = xQueueCreate(5, sizeof(FallAlert));

  if (alertQueue == NULL) {

    Serial.println("Alert queue creation failed!");

    while (true)
      delay(1000);
  }

  xTaskCreatePinnedToCore(
    telegramTask,
    "TelegramTask",
    8192,
    NULL,
    1,
    NULL,
    0
  );

  delay(2000);

  lastSample = micros();

  Serial.println("IMPROVED EMFFD FALL DETECTION");
  Serial.println("-----------------------------");
  Serial.println("ESP32 + MPU6050 + GPS + TELEGRAM");
  Serial.println("Sampling Frequency: 50 Hz");
  Serial.println("Display Interval: 5 seconds");
  Serial.println("System Started");
}

// Main loop
void loop() {

  // Read GPS continuously
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  unsigned long now = micros();

  if ((unsigned long)(now - lastSample)
      >= SAMPLE_INTERVAL) {

    lastSample += SAMPLE_INTERVAL;

    int16_t ax, ay, az, gx, gy, gz;

    if (!readSensor(ax, ay, az, gx, gy, gz))
      return;

    SensorData s;

    s.ax = ax / 2048.0f - AX_OFFSET;
    s.ay = ay / 2048.0f - AY_OFFSET;
    s.az = az / 2048.0f - AZ_OFFSET;

    s.gx = gx / 16.4f - GX_OFFSET;
    s.gy = gy / 16.4f - GY_OFFSET;
    s.gz = gz / 16.4f - GZ_OFFSET;

    s.accMag = sqrtf(
      s.ax * s.ax +
      s.ay * s.ay +
      s.az * s.az
    );

    buffer[sampleCount % BUFFER_SIZE] = s;

    sampleCount++;

    if (sampleCount >= 150) {

      unsigned long candidate = sampleCount - 125;

      bool currentFall = detectFall(candidate);

      if (currentFall) {

        fallDetectedInInterval = true;
        lastFallTime = millis();
      }

      // Check fall alert status every second
      if (sampleCount % 50 == 0) {

        // Display normal readings every 5 seconds
        // Display fall readings without extra delay
        bool showReadings =
          (sampleCount % DISPLAY_SAMPLES == 0) ||
          fallDetectedInInterval;

        if (showReadings) {

          float acc = getSample(candidate).accMag;
          float angle = orientationAngle(candidate);
          float stability = calculateStability(candidate);
          float gyro = gyroPeak(candidate);

          Serial.println("-----------------------------");

          Serial.print("Acceleration Magnitude: ");
          Serial.print(acc, 3);
          Serial.println(" g");

          Serial.print("Orientation Change: ");
          Serial.print(angle, 2);
          Serial.println(" degrees");

          Serial.print("Post-Impact Stability: ");
          Serial.print(stability, 4);
          Serial.println(" g");

          Serial.print("Gyroscope Peak Magnitude: ");
          Serial.print(gyro, 2);
          Serial.println(" deg/s");
        }

        if (fallDetectedInInterval) {

          Serial.println("Status: FALL DETECTED!");

          if (alertArmed) {

            FallAlert alert;

            alert.hasGPS =
              gps.location.isValid() &&
              gps.location.age() < 5000;

            alert.latitude = alert.hasGPS ?
              gps.location.lat() : 0;

            alert.longitude = alert.hasGPS ?
              gps.location.lng() : 0;

            if (xQueueSend(
                  alertQueue, &alert, 0) == pdTRUE) {

              alertArmed = false;
              Serial.println("Fall alert queued!");

            } else {

              Serial.println("Alert queue full!");
            }
          }

        } else {

          if (showReadings) {
            Serial.println("Status: NO FALL DETECTED");
          }

          // Allow another alert after a quiet period
          if (!alertArmed &&
              millis() - lastFallTime >= REARM_TIME) {

            alertArmed = true;
          }
        }

        if (showReadings) {
          Serial.println("-----------------------------");
        }

        fallDetectedInInterval = false;
      }
    }
  } 
}
