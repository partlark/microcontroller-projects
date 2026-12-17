#include "common.h"
#include <VL53L0X.h>
VL53L0X tof;
const int nearMM = 200, clearMM = 320;
uint32_t passes = 0;
int streak = 0;
bool armed = false;

void setup() {
  startDisplay();
  tof.setTimeout(150);
  if (!present(0x29) || !tof.init()) stopBuild("Need VL53L0X 29");
}

void loop() {
  int mm = tof.readRangeSingleMillimeters();
  bool valid = !tof.timeoutOccurred() && mm >= 50 && mm <= 800;
  if (Serial.available() && Serial.read() == 'x') {
    passes = 0;
    streak = 0;
    armed = false;
  }
  if (valid && (armed ? mm <= nearMM : mm >= clearMM)) {
    if (++streak >= 2) {
      if (armed) ++passes;
      armed = !armed;
      streak = 0;
    }
  } else streak = 0;
  frame("PASS COUNTER");
  oled.setTextSize(2);
  oled.printf("%lu", (unsigned long)passes);
  oled.setTextSize(1);
  oled.setCursor(0,38);
  if (valid) oled.printf("%d mm", mm);
  else oled.print("Check target");
  oled.setCursor(0,52);
  oled.print(armed ? "Armed" : "Clear the path");
  oled.display();
  delay(20);
}
