# ESP32 MPU6050 step counter

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](Steps/Steps.ino)
**Parts list and prices on PartLark:** [ESP32 MPU6050 step counter on PartLark](https://partlark.xyz/projects/d9s3b5nmqj/esp32-mpu6050-pedometer-step-counter-with-serial-plot)


Build a USB-powered pedometer experiment that detects peaks in acceleration. The ESP32 combines all three axes into one magnitude, estimates a moving baseline and counts distinct upward peaks. A serial plot shows how your motion compares with the threshold. This version estimates steps locally so you can tune it without a fitness account.

**Intermediate** · Peak detection and motion filtering · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![Step counter circuit schematic](wiring.svg)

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

## 3. Prepare the motion test

Use a GY-521 with AD0 biased low or high. If AD0 floats, connect it to ground on row 2 for address 0x68. Leave INT, XDA and XCL open. Tape the insulated underside of the sensor to a small rigid card. Keep the controller, display and USB cable stationary. Secure the jumper bundle to the card for strain relief. Hold the card level at your waist near the desk, with enough slack for a few centimetres of vertical motion. This is a tethered test. Stay in place and keep all cables off the floor.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. Also install **Adafruit MPU6050** by Adafruit. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [Steps.ino](Steps/Steps.ino) from its extracted folder. Keep [common.h](Steps/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D plus 0x68 or 0x69. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Rest the card on a desk for ten seconds. Send lowercase `x` over Serial Monitor to clear the estimate. A stationary sensor should stay near zero counts.
2. Open Serial Plotter at 115200 baud. If opening it resets your board, wait for the startup text to finish. The two traces are the acceleration residual in m/s² and the 1.65 m/s² trigger.
3. Make 20 gentle marching motions in place, moving the card with your waist. Compare the OLED total with a manual tally. Repeat three times at the same pace and record the differences.
4. If you miss events, lower `threshold` by 0.2 and retry. Raise it for extra counts. Keep it well above the 0.35 rearm level. A new peak must occur at least 300 ms after the previous count.

**Unexpected counts while seated?** Secure the wires and avoid bumping the desk. A shake can resemble a step. This exercise measures motion peaks and does not provide medical or fitness-grade measurements. Reset removes the tally.

## Design credit

Inspired by [Slither, a Visual Pedometer](https://www.instructables.com/Slither-a-Visual-Pedometer/) by skhackett on Instructables. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 MPU6050 step counter parts list on PartLark](https://partlark.xyz/projects/d9s3b5nmqj/esp32-mpu6050-pedometer-step-counter-with-serial-plot) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.
- 1 × [MPU6050](https://partlark.xyz/p/c-mpu-6050-gy-521-modules-00b9001fe7) - GY-521 with MPU-6050 fitted, 3.3 V supply compatible and AD0 biased low or high.

More builds: [PartLark projects](https://partlark.xyz/projects).
