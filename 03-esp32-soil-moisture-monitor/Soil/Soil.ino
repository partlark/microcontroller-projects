#include "common.h"
#include <Preferences.h>
Preferences prefs;
const int probe = 34;
int dry, wet;
bool thirsty = false;

void setup() {
  startDisplay();
  if (!prefs.begin("soil", false)) stopBuild("Storage error");
  dry = prefs.getInt("dry", -1);
  wet = prefs.getInt("wet", -1);
  Serial.println("d = dry, w = wet, x = clear");
  Serial.println("ms,mV,dry_mV,wet_mV,index");
}

void loop() {
  long total = 0;
  for (int i = 0; i < 32; ++i) {
    total += analogReadMilliVolts(probe);
    delay(5);
  }
  int mv = total / 32;
  bool valid = mv >= 160 && mv <= 3050;
  while (Serial.available()) {
    int c = Serial.read();
    if (c == 'x') {
      if (!prefs.clear()) stopBuild("Erase failed");
      dry = wet = -1;
      thirsty = false;
    }
    if (valid && (c == 'd' || c == 'w')) {
      if (!prefs.putInt(c == 'd' ? "dry" : "wet", mv)) stopBuild("Save failed");
      if (c == 'd') dry = mv;
      else wet = mv;
      thirsty = false;
    }
  }
  frame("SOIL / RELATIVE");
  oled.printf("%d mV", mv);
  oled.setCursor(0, 30);
  int indexValue = -1;
  if (!valid) oled.print("Check probe voltage");
  else if (dry < 0 || wet < 0) oled.print("Send d then w");
  else if (abs(wet - dry) < 100) oled.print("Span below 100 mV");
  else {
    int value = roundf(100.0f * (mv - dry) / (wet - dry));
    indexValue = constrain(value, 0, 100);
    if (indexValue <= 30) thirsty = true;
    if (indexValue >= 40) thirsty = false;
    oled.setTextSize(2);
    oled.printf("%d%%", indexValue);
    oled.setTextSize(1);
    oled.setCursor(0, 52);
    oled.print(thirsty ? "Check soil" : "Monitoring");
  }
  oled.display();
  Serial.printf("%lu,%d,%d,%d,%d\n", (unsigned long)millis(), mv, dry, wet, indexValue);
  delay(840);
}
