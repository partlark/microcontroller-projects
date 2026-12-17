# 16 electronics projects for Arduino Uno, Raspberry Pi Pico and ESP32

**Find every part on [PartLark](https://partlark.xyz/)** - compare offers for the boards, sensors and modules in these builds, and browse more [maker projects with parts lists](https://partlark.xyz/projects).

Build a sweeping sonar display, weigh small parts, wire a USB media console or log a plant's growing conditions. Each guide includes an editable SVG schematic, a pin list, firmware, troubleshooting checks and direct [PartLark](https://partlark.xyz/) product links.

**Start with a complete build** · [Sonar scanner](14-uno-sonar-scanner/) · [Tabletop scale](13-uno-hx711-scale/) · [Plant logger](16-pico-plant-logger/)

![Servo, sonar module, display, switch and separate regulated supply](14-uno-sonar-scanner/wiring.svg)

## Multi-component builds

| Guide | Controller | Main parts and techniques | Files |
|---|---|---|---|
| [11 · Parking distance display](11-uno-parking-assistant/) | Arduino Uno R3 | Ultrasonic sensor, display, three LEDs and a saved threshold | [SVG](11-uno-parking-assistant/wiring.svg) · [BOM](11-uno-parking-assistant/BOM.md) · [PartLark parts](https://partlark.xyz/projects/t5tn7euc9g/arduino-uno-parking-distance-display-with-ultrasonic-sensor) |
| [12 · Two-player reaction timer](12-uno-reaction-duel/) | Arduino Uno R3 | Dual input timing, three keys, three lamps and a scoreboard | [SVG](12-uno-reaction-duel/wiring.svg) · [BOM](12-uno-reaction-duel/BOM.md) · [PartLark parts](https://partlark.xyz/projects/rch5u2s3ad/arduino-uno-two-player-reaction-timer-game-with-tm1637-score) |
| [13 · Calibrated tabletop scale](13-uno-hx711-scale/) | Arduino Uno R3 | Load cell, HX711, two keys and EEPROM calibration | [SVG](13-uno-hx711-scale/wiring.svg) · [BOM](13-uno-hx711-scale/BOM.md) · [PartLark parts](https://partlark.xyz/projects/nmhzkppqkb/arduino-uno-hx711-tabletop-scale-with-load-cell-and-eeprom-c) |
| [14 · Sweeping sonar scanner](14-uno-sonar-scanner/) | Arduino Uno R3 | Servo, sonar, display, pause switch and Python polar plot | [SVG](14-uno-sonar-scanner/wiring.svg) · [BOM](14-uno-sonar-scanner/BOM.md) · [PartLark parts](https://partlark.xyz/projects/z26h94axva/arduino-uno-sweeping-sonar-scanner-with-servo-ultrasonic-sen) |
| [15 · USB media console](15-pico-media-console/) | Raspberry Pi Pico | Rotary encoder, three media keys, USB HID and OLED | [SVG](15-pico-media-console/wiring.svg) · [BOM](15-pico-media-console/BOM.md) · [PartLark parts](https://partlark.xyz/projects/vxyhsbpx46/raspberry-pi-pico-usb-media-console-with-rotary-encoder-and) |
| [16 · Plant and climate logger](16-pico-plant-logger/) | Raspberry Pi Pico | BME280, moisture probe, OLED, dry alert and CSV capture | [SVG](16-pico-plant-logger/wiring.svg) · [BOM](16-pico-plant-logger/BOM.md) · [PartLark parts](https://partlark.xyz/projects/bgfk6feegn/raspberry-pi-pico-plant-and-climate-logger-with-bme280-soil) |

## ESP32 projects

Projects 01–10 share an ESP32-WROOM-32E DevKit, 128×64 SSD1306 display and breadboard layout. Unplug USB before swapping sensors. The signal meter and clock need local Wi-Fi settings. Keep secrets.h out of uploads.

| Guide | Sensor | Files |
|---|---|---|
| [01 · BME280 weather station](01-esp32-bme280-weather-station/) | BME280 | [SVG](01-esp32-bme280-weather-station/wiring.svg) · [BOM](01-esp32-bme280-weather-station/BOM.md) · [PartLark parts](https://partlark.xyz/projects/vqv96kbque/esp32-bme280-weather-station-with-ssd1306-oled-and-pressure) |
| [02 · Network clock](02-esp32-ntp-oled-clock/) | Display only | [SVG](02-esp32-ntp-oled-clock/wiring.svg) · [BOM](02-esp32-ntp-oled-clock/BOM.md) · [PartLark parts](https://partlark.xyz/projects/m9y38akbm6/esp32-wi-fi-ntp-clock-with-local-time-utc-and-ssd1306-oled-a) |
| [03 · Soil moisture monitor](03-esp32-soil-moisture-monitor/) | HW-390 | [SVG](03-esp32-soil-moisture-monitor/wiring.svg) · [BOM](03-esp32-soil-moisture-monitor/BOM.md) · [PartLark parts](https://partlark.xyz/projects/3escdn92zz/esp32-capacitive-soil-moisture-monitor-with-two-point-calibr) |
| [04 · Digital spirit level](04-esp32-mpu6050-digital-level/) | MPU6050 | [SVG](04-esp32-mpu6050-digital-level/wiring.svg) · [BOM](04-esp32-mpu6050-digital-level/BOM.md) · [PartLark parts](https://partlark.xyz/projects/5vh255966s/esp32-digital-spirit-level-with-mpu6050-and-ssd1306-oled) |
| [05 · Optical distance meter](05-esp32-vl53l0x-distance-meter/) | VL53L0X | [SVG](05-esp32-vl53l0x-distance-meter/wiring.svg) · [BOM](05-esp32-vl53l0x-distance-meter/BOM.md) · [PartLark parts](https://partlark.xyz/projects/egw56p8v77/esp32-vl53l0x-distance-meter-with-oled-millimetres-and-inche) |
| [06 · Wi-Fi message board](06-esp32-wifi-message-board/) | Display only | [SVG](06-esp32-wifi-message-board/wiring.svg) · [BOM](06-esp32-wifi-message-board/BOM.md) · [PartLark parts](https://partlark.xyz/projects/suwbx8tqsm/esp32-wi-fi-oled-message-board-you-update-from-your-phone) |
| [07 · Step counter](07-esp32-mpu6050-pedometer/) | MPU6050 | [SVG](07-esp32-mpu6050-pedometer/wiring.svg) · [BOM](07-esp32-mpu6050-pedometer/BOM.md) · [PartLark parts](https://partlark.xyz/projects/d9s3b5nmqj/esp32-mpu6050-pedometer-step-counter-with-serial-plot) |
| [08 · Wi-Fi signal meter](08-esp32-wifi-signal-meter/) | Display only | [SVG](08-esp32-wifi-signal-meter/wiring.svg) · [BOM](08-esp32-wifi-signal-meter/BOM.md) · [PartLark parts](https://partlark.xyz/projects/sbqfs6jkmr/esp32-wi-fi-signal-strength-meter-with-oled-bar-graph) |
| [09 · Tilt focus timer](09-esp32-pomodoro-timer/) | MPU6050 | [SVG](09-esp32-pomodoro-timer/wiring.svg) · [BOM](09-esp32-pomodoro-timer/BOM.md) · [PartLark parts](https://partlark.xyz/projects/frkdyahmje/esp32-tilt-controlled-pomodoro-timer-with-mpu6050-and-oled) |
| [10 · Object counter](10-esp32-object-counter/) | VL53L0X | [SVG](10-esp32-object-counter/wiring.svg) · [BOM](10-esp32-object-counter/BOM.md) · [PartLark parts](https://partlark.xyz/projects/33huvahbvw/esp32-vl53l0x-object-counter-with-oled) |

## Reading and sourcing

- Extract the entire archive. Each folder opens as a GitHub guide. Open wiring.svg in a browser to zoom or Inkscape to edit. These are module-level electrical schematics. Each wire ends at a labelled terminal. Pin order follows the circuit, so always match the printed labels on the board.
- [Combined PartLark BOM](Parts.csv) gives the maximum quantity of each product for building one project at a time. Individual BOMs include materials and tools. A single listing may cover several variants. Check voltage, connector, installed headers, pack size and availability. PartLark indexes outside sellers and may earn affiliate revenue from shopping-agent links.
- Upload only the sketch for the board in use. The Uno designs use 5 V logic. ESP32 and Pico inputs use 3.3 V. Separate the projects before moving a module between boards.
- Hardware testing is pending. Each guide includes expected behaviour and failure checks. With Arduino CLI installed, run `bash verify.sh` to install dependencies and compile the ESP32 and Uno sketches. The Pico programs run on CircuitPython. The two desktop helpers use Python 3 and pyserial.

## Design references

All guides link their Instructables inspirations. These are independently drawn circuits and new implementations. Source popularity does not measure demand for this collection.

[Uno R3](https://docs.arduino.cc/hardware/uno-rev3/) · [Pico documentation](https://www.raspberrypi.com/documentation/microcontrollers/pico-series.html) · [ESP32 I²C](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/i2c.html) · [CircuitPython HID](https://docs.circuitpython.org/projects/hid/en/latest/api.html) · [PartLark projects](https://partlark.xyz/projects)

---

[PartLark](https://partlark.xyz/) is a parts search for makers. Every build here has a [parts list on PartLark](https://partlark.xyz/projects) with linked product pages.
