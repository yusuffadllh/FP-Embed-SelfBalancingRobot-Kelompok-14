#include <Arduino.h>
#include <Wire.h>

#define PIN_SDA 22
#define PIN_SCL 21
#define PIN_LED 2

uint8_t mpuAddress = 0x68;
int16_t ax, ay, az, gx, gy, gz;
float gxOffset = 0.0f;
float gyOffset = 0.0f;

bool detectMPU() {
  const uint8_t addresses[] = {0x68, 0x69};
  for (uint8_t address : addresses) {
    Wire.beginTransmission(address);
    Wire.write(0x75);
    if (Wire.endTransmission(false) != 0) continue;
    if (Wire.requestFrom(address, (uint8_t)1) != 1) continue;

    uint8_t whoAmI = Wire.read();
    Serial.printf("MPU terdeteksi di 0x%02X, WHO_AM_I = 0x%02X\n",
                  address, whoAmI);
    mpuAddress = address;
    return true;
  }
  return false;
}

void writeMPU(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(mpuAddress);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

bool readMPU() {
  Wire.beginTransmission(mpuAddress);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(mpuAddress, (uint8_t)14) != 14) return false;

  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  az = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read();
  gx = (Wire.read() << 8) | Wire.read();
  gy = (Wire.read() << 8) | Wire.read();
  gz = (Wire.read() << 8) | Wire.read();
  return true;
}

void setupMPU() {
  writeMPU(0x6B, 0x01);
  delay(100);
  writeMPU(0x1A, 0x03);
  writeMPU(0x1B, 0x08);
  writeMPU(0x1C, 0x00);
  writeMPU(0x19, 0x00);
}

void calibrateGyro() {
  Serial.println("\nLetakkan robot diam dan jangan disentuh.");
  const int samples = 1000;
  long sumX = 0, sumY = 0;
  int16_t minX = 32767, maxX = -32768;
  int16_t minY = 32767, maxY = -32768;
  int valid = 0;

  for (int i = 0; i < samples; i++) {
    if (readMPU()) {
      sumX += gx;
      sumY += gy;
      minX = min(minX, gx); maxX = max(maxX, gx);
      minY = min(minY, gy); maxY = max(maxY, gy);
      valid++;
    }
    digitalWrite(PIN_LED, (i / 25) % 2);
    delay(3);
  }

  if (valid == 0) {
    Serial.println("GAGAL: tidak ada data MPU yang terbaca.");
    return;
  }

  gxOffset = (float)sumX / valid;
  gyOffset = (float)sumY / valid;

  Serial.printf("Sampel valid : %d/%d\n", valid, samples);
  Serial.printf("Offset gyro X: %.2f LSB\n", gxOffset);
  Serial.printf("Offset gyro Y: %.2f LSB\n", gyOffset);
  Serial.printf("Rentang gyro X: %d LSB\n", maxX - minX);
  Serial.printf("Rentang gyro Y: %d LSB\n", maxY - minY);

  if (valid < 900 || (maxX - minX) >= 200 || (maxY - minY) >= 200) {
    Serial.println("PERINGATAN: sensor bergerak/noisy; ulangi kalibrasi.");
  } else {
    Serial.println("Kalibrasi selesai. Nilai offset dapat dipakai di firmware.");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  Wire.setTimeOut(5);

  if (!detectMPU()) {
    Serial.println("MPU6050 tidak terdeteksi. Periksa VCC, GND, SDA, dan SCL.");
    while (true) delay(1000);
  }

  setupMPU();
  calibrateGyro();
}

void loop() {
  static uint32_t lastPrint = 0;
  if (millis() - lastPrint >= 250) {
    lastPrint = millis();
    if (readMPU()) {
      Serial.printf("gx=%d gy=%d | gx terkoreksi=%.2f gy terkoreksi=%.2f\n",
                    gx, gy, gx - gxOffset, gy - gyOffset);
    } else {
      Serial.println("Gagal membaca data MPU.");
    }
  }
}
