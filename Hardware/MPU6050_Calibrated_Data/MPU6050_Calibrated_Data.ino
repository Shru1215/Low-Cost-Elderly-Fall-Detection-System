
#include <Wire.h>

#define MPU6050_ADDR 0x68

// Accelerometer calibration offsets
float ax_offset = -0.17478;
float ay_offset =  0.02002;
float az_offset =  0.00207;

// Gyroscope calibration offsets
float gx_offset =  0.23524;
float gy_offset =  1.34890;
float gz_offset = -0.10280;

unsigned long lastSample = 0;
int sampleCount = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  // Wake up MPU6050
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);

  if (Wire.endTransmission() != 0) {
    Serial.println("MPU6050 not detected!");
    while (true) {
      delay(1000);
    }
  }

  // Accelerometer range: +/-16g
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x1C);
  Wire.write(0x18);
  Wire.endTransmission();

  // Gyroscope range: +/-2000 degrees/sec
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x1B);
  Wire.write(0x18);
  Wire.endTransmission();

  delay(1000);

  Serial.println("========================================");
  Serial.println("ELDERLY FALL DETECTION SYSTEM");
  Serial.println("MPU6050 CALIBRATED SENSOR DATA");
  Serial.println("Sampling Frequency: 50 Hz");
  Serial.println("Accelerometer Unit: g");
  Serial.println("Gyroscope Unit: deg/s");
  Serial.println("========================================");

  Serial.println("AX(g)\tAY(g)\tAZ(g)\tGX(d/s)\tGY(d/s)\tGZ(d/s)");
}

void loop() {

  // Sampling interval: 20 milliseconds
  if (micros() - lastSample < 20000) {
    return;
  }

  lastSample = micros();

  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) {
    return;
  }

  if (Wire.requestFrom(MPU6050_ADDR, 14) != 14) {
    return;
  }

  int16_t rawAX = (Wire.read() << 8) | Wire.read();
  int16_t rawAY = (Wire.read() << 8) | Wire.read();
  int16_t rawAZ = (Wire.read() << 8) | Wire.read();

  // Skip temperature readings
  Wire.read();
  Wire.read();

  int16_t rawGX = (Wire.read() << 8) | Wire.read();
  int16_t rawGY = (Wire.read() << 8) | Wire.read();
  int16_t rawGZ = (Wire.read() << 8) | Wire.read();

  // Unit conversion and calibration
  float ax = rawAX / 2048.0 - ax_offset;
  float ay = rawAY / 2048.0 - ay_offset;
  float az = rawAZ / 2048.0 - az_offset;

  float gx = rawGX / 16.4 - gx_offset;
  float gy = rawGY / 16.4 - gy_offset;
  float gz = rawGZ / 16.4 - gz_offset;

  sampleCount++;

  // Display readings every 1 second
  if (sampleCount >= 50) {

    sampleCount = 0;

    Serial.print(ax, 4);
    Serial.print("\t");

    Serial.print(ay, 4);
    Serial.print("\t");

    Serial.print(az, 4);
    Serial.print("\t");

    Serial.print(gx, 4);
    Serial.print("\t");

    Serial.print(gy, 4);
    Serial.print("\t");

    Serial.println(gz, 4);
  }
}
