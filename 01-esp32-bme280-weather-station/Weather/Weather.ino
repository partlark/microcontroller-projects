#include "common.h"
#include <Adafruit_BME280.h>
Adafruit_BME280 bme;
float historyHPa[61];
int used = 0, nextSlot = 0;
uint32_t lastSample = 0;

void setup() {
  startDisplay();
  if (!bme.begin(0x76, &Wire) && !bme.begin(0x77, &Wire))
    stopBuild("Need BME280 76/77");
  Serial.println("ms,temp_C,RH_pct,hPa");
}

void loop() {
  float t = bme.readTemperature(), rh = bme.readHumidity();
  float p = bme.readPressure() / 100.0f;
  if (!isfinite(t) || !isfinite(rh) || !isfinite(p) || p < 300 || p > 1100)
    stopBuild("Bad sensor reading");
  uint32_t now = millis();
  if (!used || now - lastSample >= 60000UL) {
    lastSample = now;
    historyHPa[nextSlot] = p;
    nextSlot = (nextSlot + 1) % 61;
    if (used < 61) ++used;
  }
  frame("ROOM WEATHER");
  oled.setTextSize(2);
  oled.printf("%.1f C", t);
  oled.setTextSize(1);
  oled.setCursor(0, 35);
  oled.printf("%.1f%% RH  %.1f hPa", rh, p);
  oled.setCursor(0, 51);
  if (used == 61) {
    float delta = historyHPa[(nextSlot + 60) % 61] - historyHPa[nextSlot];
    oled.printf("1h change %+.1f hPa", delta);
  } else oled.printf("Trend in ~%d min", 61 - used);
  oled.display();
  Serial.printf("%lu,%.2f,%.2f,%.2f\n", (unsigned long)now, t, rh, p);
  delay(3000);
}
