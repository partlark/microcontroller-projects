#include "common.h"
#include <WiFi.h>
#include <time.h>
#if __has_include("secrets.h")
#include "secrets.h"
#else
const char *ssid = "";
const char *password = "";
#endif

// Central European time, with the EU daylight saving rules.
const char *zoneRule = "CET-1CEST,M3.5.0/2,M10.5.0/3";
uint32_t attempt;
void setup() {
  startDisplay();
  if (!*ssid) stopBuild("Create secrets.h");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  attempt = millis();
  configTzTime(zoneRule, "pool.ntp.org", "time.google.com");
}

void loop() {
  bool online = WiFi.status() == WL_CONNECTED;
  if (!online && millis() - attempt >= 30000UL) {
    WiFi.reconnect();
    attempt = millis();
  }
  time_t now = time(nullptr);
  if (now < 1704067200) {
    frame(online ? "Waiting for NTP" : "Joining WiFi");
    oled.println("Need network time");
  } else {
    struct tm here, utc;
    localtime_r(&now, &here);
    gmtime_r(&now, &utc);
    char line[22];
    strftime(line, sizeof line, "%a %d %b %Y", &here);
    frame(line);
    strftime(line, sizeof line, "%H:%M:%S", &here);
    oled.setTextSize(2);
    oled.print(line);
    oled.setTextSize(1);
    oled.setCursor(0, 36);
    strftime(line, sizeof line, "UTC %H:%M   %d %b", &utc);
    oled.print(line);
    oled.setCursor(0, 52);
    oled.print(online ? "WiFi connected" : "Offline / free-run");
  }
  oled.display();
  delay(250);
}
