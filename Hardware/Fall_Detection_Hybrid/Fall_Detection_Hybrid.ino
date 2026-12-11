#include <Wire.h>
#include <math.h>
#include <TinyGPSPlus.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <WebServer.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* botToken = "YOUR_TELEGRAM_BOT_TOKEN";
const char* chatID = "YOUR_TELEGRAM_CHAT_ID";

// Smartphone location server
WebServer server(80);

// GPS
TinyGPSPlus gps;
HardwareSerial gpsSerial(2);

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

// Display interval: 2 seconds
const unsigned long DISPLAY_SAMPLES = 100;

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

// Smartphone location
struct PhoneLocation {
  bool valid;
  double latitude;
  double longitude;
  float accuracy;
  char address[512];
  unsigned long updatedAt;
};

PhoneLocation phoneLocation = {};

SemaphoreHandle_t locationMutex;

// Location validity
const unsigned long GPS_MAX_AGE = 5000;
const unsigned long LOCATION_MAX_AGE = 60000;

// Location source
enum LocationSource {
  LOCATION_NONE,
  LOCATION_GPS,
  LOCATION_PHONE
};

// Alert management
struct FallAlert {
  bool hasLocation;
  bool freshLocation;
  LocationSource source;
  double latitude;
  double longitude;
  float accuracy;
  char address[512];
  unsigned long locationAge;
};

QueueHandle_t alertQueue;

bool alertArmed = true;
unsigned long lastFallTime = 0;

const unsigned long REARM_TIME = 10000;

// Receive smartphone location
void handleLocation() {

  if (!server.hasArg("lat") ||
      !server.hasArg("lon") ||
      !server.hasArg("accuracy")) {

    server.send(400, "text/plain",
                "Missing location data");
    return;
  }

  String latText = server.arg("lat");
  String lonText = server.arg("lon");
  String accText = server.arg("accuracy");

  char *latEnd;
  char *lonEnd;
  char *accEnd;

  double latitude =
    strtod(latText.c_str(), &latEnd);

  double longitude =
    strtod(lonText.c_str(), &lonEnd);

  float accuracy =
    strtof(accText.c_str(), &accEnd);

  if (latEnd == latText.c_str() ||
      lonEnd == lonText.c_str() ||
      accEnd == accText.c_str() ||
      *latEnd != '\0' ||
      *lonEnd != '\0' ||
      *accEnd != '\0' ||
      !isfinite(latitude) ||
      !isfinite(longitude) ||
      !isfinite(accuracy) ||
      latitude < -90 || latitude > 90 ||
      longitude < -180 || longitude > 180 ||
      accuracy <= 0) {

    server.send(400, "text/plain",
                "Invalid location data");
    return;
  }

  String address = "Address unavailable";

  if (server.hasArg("address")) {

    address = server.arg("address");

    if (address.length() == 0) {
      address = "Address unavailable";
    }
  }

  // Store smartphone location silently
  if (xSemaphoreTake(
        locationMutex,
        pdMS_TO_TICKS(50)) == pdTRUE) {

    phoneLocation.valid = true;
    phoneLocation.latitude = latitude;
    phoneLocation.longitude = longitude;
    phoneLocation.accuracy = accuracy;
    phoneLocation.updatedAt = millis();

    address.toCharArray(
      phoneLocation.address,
      sizeof(phoneLocation.address)
    );

    xSemaphoreGive(locationMutex);

    server.send(200, "text/plain",
                "Location received");

  } else {

    server.send(503, "text/plain",
                "Location storage busy");
  }
}

// Automatically select location source
FallAlert getBestLocation() {

  FallAlert alert = {};

  alert.source = LOCATION_NONE;

  // Priority 1: Fresh GPS location
  if (gps.location.isValid() &&
      gps.location.age() < GPS_MAX_AGE) {

    alert.hasLocation = true;
    alert.freshLocation = true;
    alert.source = LOCATION_GPS;

    alert.latitude = gps.location.lat();
    alert.longitude = gps.location.lng();
    alert.locationAge = gps.location.age();

    return alert;
  }

  // Priority 2: Smartphone location
  if (xSemaphoreTake(
        locationMutex,
        pdMS_TO_TICKS(5)) == pdTRUE) {

    if (phoneLocation.valid) {

      alert.hasLocation = true;
      alert.source = LOCATION_PHONE;

      alert.latitude = phoneLocation.latitude;
      alert.longitude = phoneLocation.longitude;
      alert.accuracy = phoneLocation.accuracy;

      alert.locationAge =
        millis() - phoneLocation.updatedAt;

      alert.freshLocation =
        alert.locationAge < LOCATION_MAX_AGE;

      snprintf(
        alert.address,
        sizeof(alert.address),
        "%s",
        phoneLocation.address
      );
    }

    xSemaphoreGive(locationMutex);
  }

  return alert;
}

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

bool readSensor(int16_t &ax, int16_t &ay,
                int16_t &az, int16_t &gx,
                int16_t &gy, int16_t &gz) {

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

  for (unsigned int i = 0;
       i < text.length(); i++) {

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

// Generate Google Maps location link
String getMapsLink(double latitude,
                   double longitude) {

  String link = "https://www.google.com/maps?q=";

  link += String(latitude, 6);
  link += ",";
  link += String(longitude, 6);

  return link;
}

// Send fall alert through Telegram
bool sendTelegramAlert(FallAlert alert) {

  if (WiFi.status() != WL_CONNECTED)
    return false;

  String message = "FALL DETECTED!\n";

  message += "Elderly person may have fallen.\n";
  message += "Please check immediately.\n\n";

  if (alert.hasLocation) {

    // GPS location
    if (alert.source == LOCATION_GPS) {

      message += "Location Source: GPS (NEO-6M)\n";
      message += "Location Status: Recent GPS fix\n";

    }

    // Smartphone location
    else if (alert.source == LOCATION_PHONE) {

      message += "Location Source: Smartphone\n";

      if (alert.freshLocation) {

        message += "Location Status: Recently received\n";

      } else {

        message += "Location Status: Last known location\n";
        message += "Warning: Location may not be current.\n";
      }
    }

    message += "Location age at detection: ";
    message += String(alert.locationAge / 1000);
    message += " seconds\n\n";

    // Address available from smartphone
    if (alert.source == LOCATION_PHONE) {

      message += "Address:\n";
      message += alert.address;
      message += "\n\n";
    }

    message += "Latitude: ";
    message += String(alert.latitude, 6);

    message += "\nLongitude: ";
    message += String(alert.longitude, 6);

    // Smartphone estimated accuracy
    if (alert.source == LOCATION_PHONE) {

      message += "\nEstimated Accuracy: ";
      message += String(alert.accuracy, 2);
      message += " meters";
    }

    message += "\n\nGoogle Maps Location:\n";

    message += getMapsLink(
      alert.latitude,
      alert.longitude
    );

  } else {

    message += "Location unavailable.\n";
    message += "No recent GPS fix or stored smartphone location.";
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

    success =
      response.indexOf("\"ok\":true") >= 0;
  }

  https.end();

  return success;
}

// Print location only during a fall
void printFallLocation(FallAlert alert) {

  if (!alert.hasLocation) {

    Serial.println("Location unavailable.");
    Serial.println("No recent GPS fix or stored smartphone location.");

    return;
  }

  if (alert.source == LOCATION_GPS) {

    Serial.println("Location Source: GPS (NEO-6M)");
    Serial.println("Location Status: Recent GPS fix");

  } else if (alert.source == LOCATION_PHONE) {

    Serial.println("Location Source: Smartphone");

    if (alert.freshLocation) {

      Serial.println(
        "Location Status: Recently received"
      );

    } else {

      Serial.println(
        "Location Status: Last known location"
      );

      Serial.println(
        "WARNING: Location may not be current."
      );
    }
  }

  Serial.print("Location age at detection: ");
  Serial.print(alert.locationAge / 1000);
  Serial.println(" seconds");

  Serial.print("Latitude: ");
  Serial.println(alert.latitude, 6);

  Serial.print("Longitude: ");
  Serial.println(alert.longitude, 6);

  if (alert.source == LOCATION_PHONE) {

    Serial.print("Location Accuracy: ");
    Serial.print(alert.accuracy, 2);
    Serial.println(" meters");

    Serial.println("\nAddress:");
    Serial.println(alert.address);
  }

  Serial.println("\nGoogle Maps Location Link:");

  Serial.println(
    getMapsLink(
      alert.latitude,
      alert.longitude
    )
  );
}

// Separate task for smartphone location
void locationTask(void *parameter) {

  server.on(
    "/location",
    HTTP_GET,
    handleLocation
  );

  server.begin();

  Serial.println("Smartphone Location Server Started");

  for (;;) {

    if (WiFi.status() == WL_CONNECTED) {

      server.handleClient();
    }

    vTaskDelay(pdMS_TO_TICKS(2));
  }
}

// Separate task for WiFi and Telegram
void telegramTask(void *parameter) {

  FallAlert alert;

  unsigned long lastReconnect = millis();

  for (;;) {

    if (WiFi.status() != WL_CONNECTED &&
        millis() - lastReconnect >= 10000) {

      lastReconnect = millis();

      WiFi.reconnect();
    }

    if (xQueueReceive(
          alertQueue, &alert,
          pdMS_TO_TICKS(1000)) == pdTRUE) {

      bool sent = false;

      // Retry a few times
      for (int attempt = 0;
           attempt < 3; attempt++) {

        if (WiFi.status() == WL_CONNECTED) {

          sent = sendTelegramAlert(alert);
        }

        if (sent)
          break;

        vTaskDelay(pdMS_TO_TICKS(3000));
      }

      if (sent) {

        Serial.println(
          "Telegram FALL alert sent!"
        );

      } else {

        Serial.println(
          "Telegram FALL alert failed!"
        );
      }
    }

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

// Setup
void setup() {

  Serial.begin(115200);

  // MPU6050 initialization
  Wire.begin(21, 22);
  Wire.setClock(400000);

  writeRegister(0x6B, 0x00);
  writeRegister(0x1C, 0x18);
  writeRegister(0x1B, 0x18);

  // GPS initialization
  gpsSerial.begin(
    9600,
    SERIAL_8N1,
    16,
    -1
  );

  // Create alert queue and location mutex
  alertQueue =
    xQueueCreate(5, sizeof(FallAlert));

  locationMutex = xSemaphoreCreateMutex();

  if (alertQueue == NULL ||
      locationMutex == NULL) {

    Serial.println("System initialization failed!");

    while (true)
      delay(1000);
  }

  // Connect to mobile hotspot
  WiFi.mode(WIFI_STA);

  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi...");

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED &&
         attempts < 30) {

    // Continue receiving GPS data during connection
    while (gpsSerial.available() > 0) {

      gps.encode(gpsSerial.read());
    }

    delay(1000);

    Serial.print(".");

    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi connected successfully!");

    Serial.print("ESP32 IP Address: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println("\nWiFi unavailable.");
    Serial.println("Fall detection will continue.");
  }

  // Start smartphone location task
  BaseType_t locationTaskResult =
    xTaskCreatePinnedToCore(
      locationTask,
      "LocationTask",
      8192,
      NULL,
      1,
      NULL,
      0
    );

  // Start Telegram task
  BaseType_t telegramTaskResult =
    xTaskCreatePinnedToCore(
      telegramTask,
      "TelegramTask",
      8192,
      NULL,
      1,
      NULL,
      0
    );

  if (locationTaskResult != pdPASS ||
      telegramTaskResult != pdPASS) {

    Serial.println(
      "WARNING: Network task creation failed!"
    );
  }

  delay(2000);

  lastSample = micros();

  Serial.println("-----------------------------");
  Serial.println("IMPROVED EMFFD FALL DETECTION");
  Serial.println("-----------------------------");

  Serial.println("HYBRID INDOOR AND OUTDOOR SYSTEM");

  Serial.println(
    "ESP32 + MPU6050 + GPS + SMARTPHONE + TELEGRAM"
  );

  Serial.println("Sampling Frequency: 50 Hz");
  Serial.println("Display Interval: 2 seconds");

  Serial.println("Location Selection: Automatic");
  Serial.println("Primary Source: GPS");
  Serial.println("Fallback Source: Smartphone");

  Serial.println("Hybrid Fall Detection Started");

  Serial.println("-----------------------------");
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

      // Check fall alert status every 0.5 seconds
      if (sampleCount % 25 == 0) {

        // Display normal readings every 2 seconds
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

            // Automatically select GPS or smartphone
            FallAlert alert = getBestLocation();

            // Display selected location
            printFallLocation(alert);

            // Send Telegram alert only during fall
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

            Serial.println(
              "Status: NO FALL DETECTED"
            );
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
