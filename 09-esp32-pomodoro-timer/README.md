# ESP32 tilt-controlled Pomodoro timer

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](Focus/Focus.ino)
**Parts list and prices on PartLark:** [ESP32 tilt-controlled Pomodoro timer on PartLark](https://partlark.xyz/projects/frkdyahmje/esp32-tilt-controlled-pomodoro-timer-with-mpu6050-and-oled)


Switch between a 25-minute work session and a five-minute break by turning a sensor block. The display stays upright while a separate MPU6050 on a small box senses orientation. The software waits for a stable pose, then starts the countdown. A deliberate return to the edge cancels or resets the session. Completion is visual and silent.

**Intermediate** · Orientation control and countdown timing · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![Tilt focus timer circuit schematic](wiring.svg)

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

## 3. Prepare the timer block

Use a GY-521 with AD0 biased low or high. If AD0 floats, connect it to ground on row 2 for address 0x68. Leave INT, XDA and XCL open. Tape the breakout to a small cardboard box with the components facing outward. Label the component face WORK and the opposite face REST. Add spacers so the board and pins have clearance when facing down. Leave slack in the leads. Pick a third face as the reset edge, with the sensor plane vertical. Keep the OLED separate and stationary.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. Also install **Adafruit MPU6050** by Adafruit. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [Focus.ino](Focus/Focus.ino) from its extracted folder. Keep [common.h](Focus/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D plus 0x68 or 0x69. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Stand the box on its reset edge for a full second until **Up work / down rest** appears. Lay it WORK side up. After about one second the clock starts at 25:00.
2. Tilt briefly and return. The countdown should continue. Each pose needs 800 ms of stability. Moving straight from work to rest without holding the edge does not restart the session.
3. Hold the reset edge for one second to cancel. Lay the box REST side up and look for 05:00. At zero, **DONE** stays visible until you reset on the edge.
4. To test completion quickly, temporarily change the two active durations to `10000UL` and `5000UL` milliseconds. Verify both transitions, then restore the minute expressions and upload again.

**Wrong mode?** Reverse the WORK and REST labels if the board's Z direction differs. If the device will not arm, make sure the sensor is vertical on the reset edge and that cables are not pulling it over. Power loss clears the current session.

## Design credit

Inspired by [Position Based Multifunction Cube Clock](https://www.instructables.com/Position-Based-Multifunction-Cube-Clock/) by sunyecz06 on Instructables. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 tilt-controlled Pomodoro timer parts list on PartLark](https://partlark.xyz/projects/frkdyahmje/esp32-tilt-controlled-pomodoro-timer-with-mpu6050-and-oled) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.
- 1 × [MPU6050](https://partlark.xyz/p/c-mpu-6050-gy-521-modules-00b9001fe7) - GY-521 with MPU-6050 fitted, 3.3 V supply compatible and AD0 biased low or high.

More builds: [PartLark projects](https://partlark.xyz/projects).
