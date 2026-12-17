# ESP32 digital spirit level with MPU6050

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](Level/Level.ino)
**Parts list and prices on PartLark:** [ESP32 digital spirit level with MPU6050 on PartLark](https://partlark.xyz/projects/5vh255966s/esp32-digital-spirit-level-with-mpu6050-and-ssd1306-oled)


Turn a flat piece of board into a two-axis level. The MPU6050 measures the direction of gravity and the OLED shows signed angles beside a moving dot. Zero the instrument on a reference surface and then compare a shelf or desktop to that plane. Gyro and acceleration checks suppress some moving readings. Use it for stationary comparisons near horizontal.

**Intermediate** · Gravity angles and zero adjustment · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![Digital spirit level circuit schematic](wiring.svg)

[Open the full-size SVG](wiring.svg). The symbols show electrical connections. Use the row table below for breadboard placement.

Keep the modules beside the breadboard. Use the female sockets on their header pins and the male ends in the breadboard. On a standard board A–E of a numbered row are connected. Use just that side of the centre gap. Each row below is a separate electrical connection.

| Row | A · ESP32 | B · OLED | C · MPU6050 |
|---|---|---|---|
| 1 | 3V3 | VCC | VCC |
| 2 | GND | GND | GND |
| 3 | GPIO21 | SDA | SDA |
| 4 | GPIO22 | SCL | SCL |

1. Connect the two power rows first. Use only 3V3 and GND. Keep 5V and VIN on the ESP32 disconnected.
2. Connect OLED data and clock to the indicated rows. Some screens label clock SCK. Check printed labels because VCC and GND can trade places.
3. Fill column C only where shown. A dash means leave the hole empty. Match GPIO numbers to the board markings, never the physical pin position. A module supply marked VIN is suitable only if its documentation accepts 3.3 V.

## 3. Prepare the base

Secure the GY-521 flat on a rigid base, component side up, with the printed axes parallel to the edges. Use insulating tape and leave clearance for solder joints. Anchor the cable so it cannot lift a corner. Leave INT, XDA and XCL open. Use the onboard AD0 bias or tie AD0 to ground for 0x68 if the board lacks a bias.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. Also install **Adafruit MPU6050** by Adafruit. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [Level.ino](Level/Level.ino) from its extracted folder. Keep [common.h](Level/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D plus 0x68 or 0x69. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Place the base on a known level surface. Wait for steady numbers and send lowercase `z`. Look for **ZERO SET** and **LEVEL**. A zero request is rejected during detected motion or if either raw tilt is at least 10°. Reset clears the offsets.
2. Raise one end with a spacer. With supports 200 mm apart along the base and a 10 mm height difference, expect about 2.9° on the aligned axis. Let the board settle. Reverse the high end to check that the sign reverses.
3. Return to the reference. Both corrected readings must be within ±1° for **LEVEL**. Rotate the base 180° on the same spot to check for a sloping reference or uneven feet.
4. The dot moves two pixels per degree and stops at ±12 pixels per axis. Use the numbers for larger angles. These are independent gravity inclinations, so test one axis at a time.

**Hold still, face up** appears when motion, acceleration or steep tilt trips a guard. Confirm the Z axis points up. A drifting zero can come from cable tension, warm-up or a loose mount. This is a hobby indicator for static surfaces.

## Design credit

Inspired by [MPU6050 Setup and Calibration Guide](https://www.instructables.com/MPU6050-Setup-and-Calibration-Guide/) by Tanishq Jaiswal on Instructables. See also [IncliSense](https://www.instructables.com/IncliSense/) for the dual-axis instrument concept. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 digital spirit level with MPU6050 parts list on PartLark](https://partlark.xyz/projects/5vh255966s/esp32-digital-spirit-level-with-mpu6050-and-ssd1306-oled) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.
- 1 × [MPU6050](https://partlark.xyz/p/c-mpu-6050-gy-521-modules-00b9001fe7) - GY-521 with MPU-6050 fitted, 3.3 V supply compatible and AD0 biased low or high.

More builds: [PartLark projects](https://partlark.xyz/projects).
