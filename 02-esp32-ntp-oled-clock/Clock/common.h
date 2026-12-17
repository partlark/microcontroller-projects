#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1, 100000UL, 100000UL);

bool present(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

void frame(const char *label) {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println(label);
  oled.drawFastHLine(0, 10, 128, SSD1306_WHITE);
  oled.setCursor(0, 15);
}

void stopBuild(const char *message) {
  Serial.println(message);
  frame("Check wiring");
  oled.println(message);
  oled.display();
  while (true) delay(1000);
}

void startDisplay() {
  Serial.begin(115200);
  delay(800);
  Wire.begin(21, 22, 100000);
  Serial.println("I2C devices");
  for (int i = 8; i < 120; ++i)
    if (present(i)) Serial.printf("0x%02X\n", i);
  int addr = present(0x3C) ? 0x3C : present(0x3D) ? 0x3D : 0;
  if (!addr || !oled.begin(SSD1306_SWITCHCAPVCC, addr, false, false)) {
    Serial.println("OLED missing or allocation failed");
    while (true) delay(1000);
  }
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextWrap(false);
  frame("PartLark / ESP32");
  oled.print("OLED ready");
  oled.display();
  delay(1000);
}
