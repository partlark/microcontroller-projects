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

// 0 upright sensor plane (edge), 1 face up, 2 face down.
const uint32_t durations[] = {0, 25UL*60000, 5UL*60000};
int candidate = -1, stable = -1, session = 0;
uint32_t changed = 0, started = 0;
bool ready = false;

void loop() {
  sensors_event_t a,g,t;
  if (!imu.getEvent(&a,&g,&t)) stopBuild("Read error");
  float z = a.acceleration.z;
  int pose = z > 8 ? 1 : z < -8 ? 2 : fabsf(z) < 3 ? 0 : -1;
  uint32_t now = millis();
  if (pose != candidate) {
    changed = now;
    candidate = pose;
  }
  if (pose >= 0 && pose != stable && now - changed >= 800) {
    stable = pose;
    if (!pose) {
      session = 0;
      ready = true;
    } else if (ready) {
      session = pose;
      started = now;
      ready = false;
    }
  }
  frame(session == 1 ? "FOCUS" : session == 2 ? "BREAK" : "TILT TIMER");
  if (!session) oled.print(ready ? "Up work / down rest" : "Stand on edge first");
  else {
    uint32_t elapsed = now - started;
    oled.setTextSize(2);
    if (elapsed >= durations[session]) {
      oled.print("DONE");
      // Latch completion until the sensor returns to its edge.
      started = now - durations[session];
    } else {
      unsigned long sec = (durations[session] - elapsed + 999) / 1000;
      oled.printf("%02lu:%02lu", sec/60, sec%60);
    }
    oled.setTextSize(1);
    oled.setCursor(0,48);
    oled.print("Edge cancels");
  }
  oled.display();
  delay(75);
}
