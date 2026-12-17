#include "common.h"
#include <WiFi.h>
#if __has_include("secrets.h")
#include "secrets.h"
#else
const char *ssid = "";
const char *password = "";
#endif

int readings[10], total = 0, pos = 0, used = 0;
uint32_t lastTry;

void setup() {
  startDisplay();
  if (!*ssid) stopBuild("Create secrets.h");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  lastTry = millis();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    total = used = pos = 0;
    frame("Wi-Fi signal");
    oled.print("Connecting...");
    if (millis() - lastTry >= 20000UL) {
      WiFi.reconnect();
      lastTry = millis();
    }
  } else {
    int rssi = WiFi.RSSI();
    if (used == 10) total -= readings[pos];
    else ++used;
    readings[pos] = rssi;
    pos = (pos + 1) % 10;
    total += rssi;
    int avg = roundf(float(total) / used);
    frame("MEAN SIGNAL");
    oled.setTextSize(2);
    oled.printf("%d dBm", avg);
    oled.setTextSize(1);
    oled.setCursor(0, 37);
    oled.printf("Now %d  N=%d", rssi, used);
    int width = constrain((avg + 90)*2, 0, 120);
    oled.drawRect(0, 50, 124, 12, SSD1306_WHITE);
    if (width) oled.fillRect(2, 52, width, 8, SSD1306_WHITE);
    Serial.printf("%d,%d\n", rssi, avg);
  }
  oled.display();
  delay(950);
}
