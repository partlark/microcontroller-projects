# ESP32 VL53L0X distance meter

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](Range/Range.ino)
**Parts list and prices on PartLark:** [ESP32 VL53L0X distance meter on PartLark](https://partlark.xyz/projects/egw56p8v77/esp32-vl53l0x-distance-meter-with-oled-millimetres-and-inche)


Measure a gap without touching the target. A VL53L0X time-of-flight sensor takes five readings per update and the ESP32 displays the middle value in millimetres and inches. Store a reference, then slide a box towards or away from the sensor to see the signed change. This desktop adaptation isolates the ranging feature of a larger pocket tool.

**Intermediate** · Median filtering and relative measurement · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![Optical distance meter circuit schematic](wiring.svg)

[Open the full-size SVG](wiring.svg). The symbols show electrical connections. Use the row table below for breadboard placement.

Keep the modules beside the breadboard. Use the female sockets on their header pins and the male ends in the breadboard. On a standard board A–E of a numbered row are connected. Use just that side of the centre gap. Each row below is a separate electrical connection.

| Row | A · ESP32 | B · OLED | C · VL53L0X |
|---|---|---|---|
| 1 | 3V3 | VCC | VCC |
| 2 | GND | GND | GND |
| 3 | GPIO21 | SDA | SDA |
| 4 | GPIO22 | SCL | SCL |

1. Connect the two power rows first. Use only 3V3 and GND. Keep 5V and VIN on the ESP32 disconnected.
2. Connect OLED data and clock to the indicated rows. Some screens label clock SCK. Check printed labels because VCC and GND can trade places.
3. Fill column C only where shown. A dash means leave the hole empty. Match GPIO numbers to the board markings, never the physical pin position. A module supply marked VIN is suitable only if its documentation accepts 3.3 V.

## 3. Prepare the target

Mount the sensor facing the centre of a flat, opaque card. Remove any shipping film over the optical windows. Start indoors at about 200 mm with no glass or enclosure in front. Leave GPIO1 open and use the breakout's onboard XSHUT pull-up. Keep the optics intact and use the module as supplied.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. Also install **VL53L0X** by Pololu. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [Range.ino](Range/Range.ino) from its extracted folder. Keep [common.h](Range/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D plus 0x29. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Measure from the sensor face to a matte white card with a ruler. Try 100, 200 and 400 mm. Record five displayed values at each position and compare their spread and offset.
2. At 200 mm send lowercase `r`. Look for a change near zero. Move the card 50 mm further away and expect roughly +50 mm. Moving closer gives a negative value.
3. Send `x` to clear the reference. Reset also clears it. Block the beam with a card closer than 50 mm and then restore the target. The sketch rejects a batch if any reading times out or falls outside 50–800 mm.
4. Repeat with dark cardboard. Surface colour, angle and ambient light can change the usable range. The software window does not guarantee accuracy or detect every bad return.

**Check target** means a batch failed. Return to the white card indoors. If the scan misses 0x29, inspect XSHUT, module type and supply. A constant offset can come from starting the ruler at the board edge instead of the optical face.

## Design credit

Inspired by [All-In-One Pocket Tool](https://www.instructables.com/All-In-One-Pocket-Tool-Thermal-Camera-Level-Meter-/) by AlenJecob on Instructables. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 VL53L0X distance meter parts list on PartLark](https://partlark.xyz/projects/egw56p8v77/esp32-vl53l0x-distance-meter-with-oled-millimetres-and-inche) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.
- 1 × [VL53L0X](https://partlark.xyz/p/c-vl53l0x-v2-tof-ranging-module-45219e20f9) - V2 breakout with 3.3 V input, native I²C and onboard XSHUT pull-up. Avoid UART bridges and VL53L1X.

More builds: [PartLark projects](https://partlark.xyz/projects).
