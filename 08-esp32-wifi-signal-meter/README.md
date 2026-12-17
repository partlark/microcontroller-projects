# ESP32 Wi-Fi signal strength meter

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](SignalMeter/SignalMeter.ino)
**Parts list and prices on PartLark:** [ESP32 Wi-Fi signal strength meter on PartLark](https://partlark.xyz/projects/sbqfs6jkmr/esp32-wi-fi-signal-strength-meter-with-oled-bar-graph)


Compare two candidate locations for a Wi-Fi device using an ESP32 and a small display. The screen shows the most recent signal reading, a rolling average of up to ten samples and a bar graph. The meter measures the connection to your configured 2.4 GHz network. It requires no internet service and reports received power in dBm.

**Intermediate** · Rolling averages and signal mapping · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![Wi-Fi signal meter circuit schematic](wiring.svg)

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

Inside the SignalMeter sketch folder copy `secrets.example.h` to `secrets.h`. Fill the quoted strings with your own 2.4 GHz network name and password. Keep the local file out of Git and remove it before sharing a ZIP. Use a laptop for power if you want to move between rooms. Fix the board orientation and keep the antenna end clear of metal and fingers.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. The remaining libraries come with the ESP32 core. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [SignalMeter.ino](SignalMeter/SignalMeter.ino) from its extracted folder. Keep [common.h](SignalMeter/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Start a few metres from the access point. Wait until the count reaches N=10, roughly ten seconds after connection. Record the mean. A reading of −50 dBm is stronger than −70 dBm.
2. Move to a second position and wait until ten new samples replace the old window. Compare three readings there with three from the first location. Keep your body and board aligned the same way.
3. The bar spans −90 to −30 dBm and clamps at its ends. The number above it remains the measured average. The serial stream gives the current and average readings as two comma-separated integers.
4. Turn off your own test hotspot briefly. Expect **Connecting...** and a fresh sample window after reconnection. While disconnected the sketch requests a reconnect every 20 seconds.

**Unexpected jumps?** Try measuring away from metal and other people. Mesh networks may move the ESP32 between access points. Signal strength alone cannot tell you download speed. If it never connects, check the credentials and 2.4 GHz availability.

## Design credit

Inspired by [Silly Wireless AP Monitor](https://www.instructables.com/Silly-Wireless-AP-Monitor-With-ESP8266-and-OLED-Di/) by arduinocelentano on Instructables. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 Wi-Fi signal strength meter parts list on PartLark](https://partlark.xyz/projects/sbqfs6jkmr/esp32-wi-fi-signal-strength-meter-with-oled-bar-graph) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.

More builds: [PartLark projects](https://partlark.xyz/projects).
