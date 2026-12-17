#include "common.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
Adafruit_MPU6050 imu;
float zeroX = 0, zeroY = 0;
bool calibrated = false;

void setup() {
  startDisplay();
  if (!imu.begin(0x68, &Wire) && !imu.begin(0x69, &Wire))
    stopBuild("Need MPU6050 68/69");
  imu.setAccelerometerRange(MPU6050_RANGE_2_G);
  imu.setFilterBandwidth(MPU6050_BAND_5_HZ);
  Serial.println("Send z on a known level surface");
}

void loop() {
  float x = 0, y = 0, z = 0;
  bool steady = true;
  for (int i = 0; i < 16; ++i) {
    sensors_event_t a, g, t;
    if (!imu.getEvent(&a, &g, &t)) stopBuild("Read failed");
    x += a.acceleration.x / 16;
    y += a.acceleration.y / 16;
    z += a.acceleration.z / 16;
    if (fabsf(g.gyro.x) + fabsf(g.gyro.y) + fabsf(g.gyro.z) > 0.18f)
      steady = false;
    delay(10);
  }
  float norm = sqrtf(x*x + y*y + z*z);
  steady = steady && norm > 9.2f && norm < 10.4f && z > 7;
  float ax = atan2f(x, hypotf(y,z)) * RAD_TO_DEG;
  float ay = atan2f(y, hypotf(x,z)) * RAD_TO_DEG;
  while (Serial.available()) {
    if (Serial.read() == 'z') {
      if (steady && fabsf(ax) < 10 && fabsf(ay) < 10) {
        zeroX = ax;
        zeroY = ay;
        calibrated = true;
      } else Serial.println("Zero rejected");
    }
  }
  ax -= zeroX;
  ay -= zeroY;
  frame(calibrated ? "TILT / ZERO SET" : "TILT / SEND z");
  if (!steady) oled.print("Hold still, face up");
  else {
    oled.printf("X %+5.1f deg", ax);
    oled.setCursor(0, 30);
    oled.printf("Y %+5.1f deg", ay);
    oled.setCursor(0, 50);
    if (calibrated && fabsf(ax) <= 1 && fabsf(ay) <= 1) oled.print("LEVEL");
    oled.drawCircle(102, 36, 20, SSD1306_WHITE);
    oled.drawCircle(102, 36, 4, SSD1306_WHITE);
    int dx = roundf(ax * 2), dy = roundf(ay * 2);
    oled.fillCircle(102 + constrain(dx,-12,12), 36 - constrain(dy,-12,12), 2, SSD1306_WHITE);
  }
  oled.display();
}
