#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
url=https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index --additional-urls "$url"
arduino-cli core install esp32:esp32@3.2.1 --additional-urls "$url"
arduino-cli lib update-index
arduino-cli lib install "Adafruit SSD1306" "Adafruit GFX Library" "Adafruit Unified Sensor" "Adafruit BusIO" "Adafruit BME280 Library" "Adafruit MPU6050" "VL53L0X"
arduino-cli core install arduino:avr
arduino-cli lib install "TM1637" "Servo" "HX711 Arduino Library"
for sketch in */*/*.ino; do
  case "$sketch" in
    *-uno-*/*) board=arduino:avr:uno ;;
    *) board=esp32:esp32:esp32 ;;
  esac
  arduino-cli compile --fqbn "$board" "$(dirname "$sketch")"
done
