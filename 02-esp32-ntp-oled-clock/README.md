# ESP32 Wi-Fi NTP clock with local time and UTC

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](Clock/Clock.ino)
**Parts list and prices on PartLark:** [ESP32 Wi-Fi NTP clock with local time and UTC on PartLark](https://partlark.xyz/projects/m9y38akbm6/esp32-wi-fi-ntp-clock-with-local-time-utc-and-ssd1306-oled-a)


Build a desk clock that shows local time down to the second, plus UTC and its date for colleagues in other time zones. The ESP32 asks an internet time server for the time, then applies daylight saving rules locally. If Wi-Fi drops, the clock keeps ticking on the ESP32 and labels the display offline. A cold start needs network access.

**Intermediate** · Network time and daylight saving · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![Network clock circuit schematic](wiring.svg)

[Open the full-size SVG](wiring.svg). The symbols show electrical connections. Use the row table below for breadboard placement.

Keep the modules beside the breadboard. Use the female sockets on their header pins and the male ends in the breadboard. On a standard board A–E of a numbered row are connected. Use just that side of the centre gap. Each row below is a separate electrical connection.

| Row | A · ESP32 | B · OLED | C · Unused |
|---|---|---|---|
| 1 | 3V3 | VCC | — |
| 2 | GND | GND | — |
| 3 | GPIO21 | SDA | — |
| 4 | GPIO22 | SCL | — |

1. Connect the two power rows first. Use only 3V3 and GND. Keep 5V and VIN on the ESP32 disconnected.
2. Connect OLED data and clock to the indicated rows. Some screens label clock SCK. Check printed labels because VCC and GND can trade places.
3. Fill column C only where shown. A dash means leave the hole empty. Match GPIO numbers to the board markings, never the physical pin position. A module supply marked VIN is suitable only if its documentation accepts 3.3 V.

## 3. Prepare the network

Use a 2.4 GHz network with internet access and no browser sign-in. In the Clock sketch directory copy `secrets.example.h` to `secrets.h`. Replace the two empty strings with your network name and password. Keep the quotes. Escape any embedded double quote with a backslash. Save the file locally and leave it out of commits and shared ZIPs.

The default `zoneRule` follows Berlin time. For year-round UTC use `UTC0`. For New York use `EST5EDT,M3.2.0/2,M11.1.0/2`. These are POSIX rules. Changing the rule requires another upload.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. The remaining libraries come with the ESP32 core. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [Clock.ino](Clock/Clock.ino) from its extracted folder. Keep [common.h](Clock/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Watch for `Joining WiFi`, then `Waiting for NTP`. A fast connection can skip either message. Once the clock receives valid time, compare the UTC line with a trusted clock.
2. Check the local date too. For Berlin at 23:30 UTC on 15 January, the local display should read 00:30 on 16 January. In July the offset is normally two hours.
3. Temporarily turn off your test hotspot without disconnecting USB. Confirm that seconds advance in offline mode. Restore the hotspot and allow at least 30 seconds for a retry. The Wi-Fi label reports association, not the freshness of the last sync.
4. Power-cycle with the network available and confirm the clock recovers. There is no battery-backed clock.

**Stuck joining?** Check credentials, signal strength and the 2.4 GHz band. **Stuck waiting?** Check DNS and outbound NTP on UDP 123. A consistent one-hour error usually points to the time zone rule.

## Design credit

Inspired by [ESP32 Clock Using WiFi, ESP-NOW, & Cellular](https://www.instructables.com/ESP32-Clock-Using-WiFi-ESP-NOW-Cellular/) by Proto G on Instructables. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 Wi-Fi NTP clock with local time and UTC parts list on PartLark](https://partlark.xyz/projects/m9y38akbm6/esp32-wi-fi-ntp-clock-with-local-time-utc-and-ssd1306-oled-a) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.

More builds: [PartLark projects](https://partlark.xyz/projects).
