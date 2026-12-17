#include "common.h"
#include <VL53L0X.h>
VL53L0X tof;
int baseline = 0;

void setup() {
  startDisplay();
  tof.setTimeout(150);
  if (!present(0x29) || !tof.init()) stopBuild("Need VL53L0X 29");
  Serial.println("Send r for reference, x to clear");
}

void loop() {
  int samples[5];
  bool valid = true;
  for (int i = 0; i < 5; i++) {
    int mm = tof.readRangeSingleMillimeters();
    if (tof.timeoutOccurred() || mm < 50 || mm > 800) {
      valid = false;
      break;
    }
    int j = i;
    while (j > 0 && samples[j-1] > mm) {
      samples[j] = samples[j-1];
      --j;
    }
    samples[j] = mm;
  }
  while (Serial.available()) {
    int c = Serial.read();
    if (c == 'x') baseline = 0;
    if (c == 'r' && valid) baseline = samples[2];
  }
  frame("RANGE / 50-800 mm");
  if (!valid) oled.print("Check target");
  else {
    int mm = samples[2];
    oled.setTextSize(2);
    oled.printf("%d mm", mm);
    oled.setTextSize(1);
    oled.setCursor(0, 38);
    if (baseline) oled.printf("Change %+d mm", mm - baseline);
    else oled.print("Send r for reference");
    oled.setCursor(0, 52);
    oled.printf("%.2f inches", mm / 25.4f);
    Serial.println(mm);
  }
  oled.display();
  delay(120);
}
