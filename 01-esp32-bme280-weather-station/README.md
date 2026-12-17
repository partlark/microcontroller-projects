# ESP32 weather station with BME280 and OLED

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](Weather/Weather.ino)
**Parts list and prices on PartLark:** [ESP32 weather station with BME280 and OLED on PartLark](https://partlark.xyz/projects/vqv96kbque/esp32-bme280-weather-station-with-ssd1306-oled-and-pressure)


See temperature, relative humidity and local air pressure at a glance. Leave the station running for an hour and a fourth line shows how far pressure has moved. The OLED updates every few seconds while a 61-slot buffer keeps one pressure sample per minute. A serial CSV stream makes it easy to compare conditions before and after opening a window. This indoor version works offline.

**Intermediate** · Pressure trends and serial logging · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![BME280 weather station circuit schematic](wiring.svg)

[Open the full-size SVG](wiring.svg). The symbols show electrical connections. Use the row table below for breadboard placement.

Keep the modules beside the breadboard. Use the female sockets on their header pins and the male ends in the breadboard. On a standard board A–E of a numbered row are connected. Use just that side of the centre gap. Each row below is a separate electrical connection.

| Row | A · ESP32 | B · OLED | C · BME280 |
|---|---|---|---|
| 1 | 3V3 | VCC | VCC |
| 2 | GND | GND | GND |
| 3 | GPIO21 | SDA | SDA |
| 4 | GPIO22 | SCL | SCL |

1. Connect the two power rows first. Use only 3V3 and GND. Keep 5V and VIN on the ESP32 disconnected.
2. Connect OLED data and clock to the indicated rows. Some screens label clock SCK. Check printed labels because VCC and GND can trade places.
3. Fill column C only where shown. A dash means leave the hole empty. Match GPIO numbers to the board markings, never the physical pin position. A module supply marked VIN is suitable only if its documentation accepts 3.3 V.

## 3. Prepare the sensor

Place the BME280 in free air away from the ESP32 regulator and out of sunlight. For a six-pin breakout, SCK means SCL and SDI means SDA in I²C mode. Use a board already strapped for I²C or tie CSB to 3V3 and SDO to GND with two additional leads in rows 1 and 2. This selects 0x76. Leave the sensor vent unobstructed.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. Also install **Adafruit BME280 Library** by Adafruit. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [Weather.ino](Weather/Weather.ino) from its extracted folder. Keep [common.h](Weather/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D plus 0x76 or 0x77. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Wait several minutes for the board temperature to settle. Check for °C, % RH and hPa. The serial header is `ms,temp_C,RH_pct,hPa`. Time is milliseconds since boot.
2. Place a slightly damp cloth nearby without touching the sensor. Relative humidity should rise, then drift back after you remove it. Avoid condensation.
3. Leave USB connected for about 60 minutes. The countdown gives way to the latest minute sample minus the sample 60 intervals earlier. A change from 1008.4 to 1009.0 hPa gives +0.6 hPa. Reset clears this history.
4. To plot a session, capture the serial stream starting at the CSV header and import it into a spreadsheet. Divide the first column by 60000 for elapsed minutes.

**If pressure disagrees with a weather app**, compare station pressure at the same elevation. Apps often publish sea-level pressure. If the address appears but initialization fails, inspect the chip model. A BMP280 lacks humidity and fails the BME280 identity check.

## Design credit

Inspired by [ESP32 WiFi Weather Station](https://www.instructables.com/ESP32-WiFi-Weather-Station-With-a-BME280-Sensor/) by educ8s on Instructables. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 weather station with BME280 and OLED parts list on PartLark](https://partlark.xyz/projects/vqv96kbque/esp32-bme280-weather-station-with-ssd1306-oled-and-pressure) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.
- 1 × [BME280](https://partlark.xyz/p/c-bme280-modules-2a795a7929) - 3.3 V I²C breakout with humidity. Select BME280 explicitly, even if the listing title also mentions BMP280.

More builds: [PartLark projects](https://partlark.xyz/projects).
