#include "common.h"
#include <WiFi.h>
#include <WebServer.h>
#include <esp_system.h>

WebServer server(80);
const char page[] = R"HTML(<!doctype html><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Desk sign</title><style>body{font:20px system-ui;margin:10%;color:#16334b}input,button{font:inherit;padding:.5em;max-width:90%}</style>
<h1>Desk sign</h1><form action="/show" method="post">
<p>Up to 30 printable ASCII characters. Each row holds 10.</p>
<input name="msg" maxlength="30" required><button>Display</button></form>
<p><a href="/">Reload form</a></p>)HTML";

void showMessage() {
  String message = server.arg("msg");
  message.trim();
  bool ok = message.length() > 0 && message.length() <= 30;
  for (size_t i = 0; i < message.length(); ++i)
    if (message[i] < 32 || message[i] > 126) ok = false;
  if (!ok) {
    server.send(400, "text/plain", "Use 1-30 printable ASCII characters. Go back to retry.");
    return;
  }
  oled.clearDisplay();
  oled.setTextSize(2);
  for (size_t i = 0; i < message.length(); i += 10) {
    oled.setCursor(4, 4 + 2*i);
    oled.print(message.substring(i, i+10));
  }
  oled.display();
  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "Displayed");
}

void setup() {
  startDisplay();
  WiFi.mode(WIFI_AP);
  char key[17];
  snprintf(key, sizeof key, "%08lx%08lx", (unsigned long)esp_random(), (unsigned long)esp_random());
  if (!WiFi.softAP("PartLark-Sign", key)) stopBuild("AP startup failed");
  frame("Join PartLark-Sign");
  oled.println(key);
  oled.println();
  oled.println("Open with http://");
  oled.print(WiFi.softAPIP().toString());
  oled.display();
  server.on("/", HTTP_GET, [](){ server.send(200, "text/html", page); });
  server.on("/show", HTTP_POST, showMessage);
  server.begin();
}

void loop() {
  server.handleClient();
  delay(2);
}
