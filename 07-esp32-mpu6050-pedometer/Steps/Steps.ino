#include "common.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
Adafruit_MPU6050 imu;

void setup() {
  startDisplay();
  if (!imu.begin(0x68, &Wire) && !imu.begin(0x69, &Wire))
    stopBuild("Need MPU6050 68/69");
  imu.setAccelerometerRange(MPU6050_RANGE_4_G);
  imu.setFilterBandwidth(MPU6050_BAND_10_HZ);
}

uint32_t steps = 0, previousStep = 0, refreshed = 0;
float baseline = 0;
bool armed = false;
const float threshold = 1.65f;

void loop() {
  sensors_event_t a,g,t;
  if (!imu.getEvent(&a,&g,&t)) stopBuild("Read error");
  float x=a.acceleration.x, y=a.acceleration.y, z=a.acceleration.z;
  float magnitude = sqrtf(x*x+y*y+z*z);
  if (!baseline) baseline = magnitude;
  baseline += 0.06f * (magnitude - baseline);
  float peak = magnitude - baseline;
  uint32_t now = millis();
  if (peak < 0.35f) armed = true;
  if (armed && peak >= threshold) {
    if (now - previousStep >= 300) {
      ++steps;
      previousStep = now;
    }
    armed = false;
  }
  if (Serial.available() && Serial.read() == 'x') steps = 0;
  Serial.printf("%.2f,%.2f\n", peak, threshold);
  if (now - refreshed >= 300) {
    refreshed = now;
    frame("STEP ESTIMATE");
    oled.setTextSize(2);
    oled.printf("%lu", (unsigned long)steps);
    oled.setTextSize(1);
    oled.setCursor(0,48);
    oled.print("x to reset");
    oled.display();
  }
  delay(16);
}
