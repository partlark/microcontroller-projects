# ESP32 VL53L0X object counter

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](Passes/Passes.ino)
**Parts list and prices on PartLark:** [ESP32 VL53L0X object counter on PartLark](https://partlark.xyz/projects/33huvahbvw/esp32-vl53l0x-object-counter-with-oled)


Count objects passing across a short gap on a workbench. A fixed backstop gives the distance sensor a repeatable view when the path is clear. Two consecutive near readings count one object. Two clear readings prepare the next count. This single-sensor adaptation counts passes in either direction and cannot infer occupancy.

**Intermediate** · Thresholds and duplicate suppression · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![Object counter circuit schematic](wiring.svg)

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

## 3. Prepare the counting lane

Fix the VL53L0X pointing horizontally at a matte white backstop about 450 mm from the sensor face. Use a breakout with XSHUT pulled high. Leave GPIO1 open. Remove shipping film and avoid direct sunlight. Mark a lane 100–150 mm from the sensor. Pass opaque boxes or a card through that lane, keeping the backstop visible between objects.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. Also install **VL53L0X** by Pololu. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [Passes.ino](Passes/Passes.ino) from its extracted folder. Keep [common.h](Passes/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D plus 0x29. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Power on with the lane empty. Confirm a reading near 450 mm and the word **Armed**. Send lowercase `x` to clear the count if needed.
2. Hold a card 150 mm from the sensor for one second. Expect one count and **Clear the path**. Keep the card stationary for five seconds. The number should stay unchanged.
3. Move the card back to 260 mm. It is still inside the gap between thresholds, so the counter stays disarmed. Remove it completely for one second. Check for **Armed** before the next pass.
4. Pass ten objects one at a time. Compare the result with your tally. If counts are missed, slow down or increase spacing. The sensor needs two readings at or below 200 mm to count and two at or above 320 mm to rearm.

**Check target** indicates a timeout or a value outside 50–800 mm. Invalid readings break the streak. Try a larger matte backstop. If tuning `nearMM` and `clearMM`, keep the first smaller than the second and both inside the working window. Counts clear on reset.

## Design credit

Inspired by [Ultrasonic Occupancy Counter](https://www.instructables.com/Occupancy-Counter-2-way/) by Harrrry on Instructables. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 VL53L0X object counter parts list on PartLark](https://partlark.xyz/projects/33huvahbvw/esp32-vl53l0x-object-counter-with-oled) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.
- 1 × [VL53L0X](https://partlark.xyz/p/c-vl53l0x-v2-tof-ranging-module-45219e20f9) - V2 breakout with 3.3 V input, native I²C and onboard XSHUT pull-up. Avoid UART bridges and VL53L1X.

More builds: [PartLark projects](https://partlark.xyz/projects).
