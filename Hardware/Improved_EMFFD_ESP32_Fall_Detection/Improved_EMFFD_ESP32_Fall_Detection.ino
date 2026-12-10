
#include <Wire.h>
#include <math.h>

#define MPU_ADDR 0x68

// Existing calibration offsets
const float AX_OFFSET = -0.17478;
const float AY_OFFSET =  0.02002;
const float AZ_OFFSET =  0.00207;

const float GX_OFFSET =  0.23524;
const float GY_OFFSET =  1.34890;
const float GZ_OFFSET = -0.10280;

// Sampling: 50 Hz
const unsigned long SAMPLE_INTERVAL = 20000;
unsigned long lastSample = 0;

// Improved EMFFD thresholds - unchanged
const float ACC_THRESHOLD = 1.15f;
const float ANGLE_THRESHOLD = 40.0f;
const float STABILITY_THRESHOLD = 0.020f;
const float GYRO_THRESHOLD = 20.0f;

// Store recent readings
const int BUFFER_SIZE = 256;

struct SensorData {
  float ax, ay, az;
  float gx, gy, gz;
  float accMag;
};

SensorData buffer[BUFFER_SIZE];

unsigned long sampleCount = 0;

// Status management
// A detected fall stays active until the next status update.
// After a full reporting interval without another detection,
// the status returns to normal.
bool fallDetectedInInterval = false;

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

  read16(); // Skip temperature

  gx = read16();
  gy = read16();
  gz = read16();

  return true;
}

// Access sample using absolute index
SensorData getSample(unsigned long index) {
  return buffer[index % BUFFER_SIZE];
}

// Calculate mean acceleration vector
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

// Calculate orientation angle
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

// Calculate post-impact stability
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

// Check gyroscope peak around impact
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

void setup() {

  Serial.begin(115200);

  Wire.begin(21, 22);
  Wire.setClock(400000);

  writeRegister(0x6B, 0x00);

  writeRegister(0x1C, 0x18); // +/-16 g
  writeRegister(0x1B, 0x18); // +/-2000 deg/s

  delay(2000);

  lastSample = micros();

  Serial.println("IMPROVED EMFFD FALL DETECTION");
  Serial.println("-----------------------------");
  Serial.println("ESP32 + MPU SENSOR");
  Serial.println("Sampling Frequency: 50 Hz");
  Serial.println("System Started");
}

void loop() {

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

    // Wait until enough samples are available
    if (sampleCount >= 150) {

      unsigned long candidate = sampleCount - 125;

      // Check for fall on every sample
      bool currentFall = detectFall(candidate);

      // Remember any fall detected during this interval
      if (currentFall) {
        fallDetectedInInterval = true;
      }

      // Display four features and ONE status per second
      if (sampleCount % 50 == 0) {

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

        // Display only one status
        if (fallDetectedInInterval) {
          Serial.println("Status: FALL DETECTED!");
        } else {
          Serial.println("Status: NO FALL DETECTED");
        }

        Serial.println("-----------------------------");

        // Reset for the next one-second interval
        fallDetectedInInterval = false;
      }
    }
  }
}
