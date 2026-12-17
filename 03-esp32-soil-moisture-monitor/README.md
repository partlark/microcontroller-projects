# ESP32 capacitive soil moisture monitor

[All builds](../README.md) · [PartLark BOM](BOM.md) · [CSV](BOM.csv) · [Arduino sketch](Soil/Soil.ino)
**Parts list and prices on PartLark:** [ESP32 capacitive soil moisture monitor on PartLark](https://partlark.xyz/projects/3escdn92zz/esp32-capacitive-soil-moisture-monitor-with-two-point-calibr)


Teach a plant monitor what dry and freshly watered soil look like in your own pot. The ESP32 averages 32 readings, stores two calibration points in flash and displays a relative moisture index. An alert appears at 30% and clears at 40%, so small changes around one threshold won't make the message flicker. Serial output lets you record a drying cycle on a computer.

**Intermediate** · Two-point calibration and flash storage · USB powered

## 1. Prepare the bench

Check the [parts and variant notes](BOM.md). Use one [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) and a four-pin I²C OLED. Check that the headers are soldered. Plug the ESP32 into your computer by itself first and identify the new serial port. Disconnect USB before fitting any jumpers.

## 2. Wire by label

![Soil moisture monitor circuit schematic](wiring.svg)

[Open the full-size SVG](wiring.svg). The symbols show electrical connections. Use the row table below for breadboard placement.

Keep the modules beside the breadboard. Use the female sockets on their header pins and the male ends in the breadboard. On a standard board A–E of a numbered row are connected. Use just that side of the centre gap. Each row below is a separate electrical connection.

| Row | A · ESP32 | B · OLED | C · HW-390 |
|---|---|---|---|
| 1 | 3V3 | VCC | VCC |
| 2 | GND | GND | GND |
| 3 | GPIO21 | SDA | — |
| 4 | GPIO22 | SCL | — |
| 5 | GPIO34 | — | AO |

1. Connect the two power rows first. Use only 3V3 and GND. Keep 5V and VIN on the ESP32 disconnected.
2. Connect OLED data and clock to the indicated rows. Some screens label clock SCK. Check printed labels because VCC and GND can trade places.
3. Fill column C only where shown. A dash means leave the hole empty. Match GPIO numbers to the board markings, never the physical pin position. A module supply marked VIN is suitable only if its documentation accepts 3.3 V.

## 3. Prepare the probe

Keep the board and USB connection away from the pot. Check the probe's printed polarity and use its analog output, sometimes labelled AOUT or SIG. Choose a 3.3 V powered probe whose output stays within 0–3.3 V. GPIO34 is an input on ADC1. Keep the probe electronics and connector above the soil and away from splashes. Mark a repeatable insertion depth below the electronics.

## 4. Install and upload

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). In Preferences add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs. In Boards Manager install **esp32 by Espressif Systems** version 3.x.
2. In Library Manager install **Adafruit SSD1306** and **Adafruit GFX Library**. The remaining libraries come with the ESP32 core. Accept all dependencies, including Adafruit BusIO and Adafruit Unified Sensor when offered.
3. Open [Soil.ino](Soil/Soil.ino) from its extracted folder. Keep [common.h](Soil/common.h) beside it. Choose **ESP32 Dev Module**, reconnect USB, select the board port and click Verify, then Upload.
4. Open Serial Monitor at **115200 baud** and press EN once. Expect an I²C scan showing 0x3C or 0x3D only, because the probe uses analog input. The display briefly says **OLED ready**. Reset repeats the scan.

If upload stalls at Connecting, hold BOOT until writing starts, then release it. If there is no port, try a known data cable. For a blank display, disconnect power and check the screen address, controller and SDA/SCL order. A device can acknowledge its address even with the wrong display driver.

## 5. Test and calibrate

1. Use a sample of dry potting mix of the same kind as the plant's soil. Insert the probe to your mark, avoid air pockets and wait for a stable millivolt reading. Send lowercase `d` in Serial Monitor.
2. Water a second sample evenly away from electronics. Let excess water drain. Insert the probe to the same depth and send `w` once stable. The endpoints survive a restart. Send `x` to erase both.
3. Read the serial columns as elapsed milliseconds, present mV, dry mV, wet mV and index. An index of −1 means unavailable. A span under 100 mV is rejected. Recheck depth, power and contact if the span is small.
4. With 2500 mV dry and 1500 mV wet, 2000 mV maps to 50%. The calculation also handles the opposite polarity. Values beyond the endpoints clamp to 0 or 100. Reinsert in the dry sample to see **Check soil**, then in the wet sample to clear it.
5. Compare the reading with a manual soil check over several days. Adjust the two thresholds together in the sketch for your plant. Preserve a gap between them.

**Check probe voltage** means the average is outside the chosen 160–3050 mV working window. Check AO and ground first. A disconnected analog pin can also give plausible noise. This percentage is a local scale, not volumetric water content.

## Design credit

Inspired by [Logging Capacitive Soil Moisture Sensor](https://www.instructables.com/Logging-Capacitive-Soil-Moisture-Sensor/) by Jimbo Rand on Instructables. This build uses its own sketch and wiring. Use the schematic above throughout.

## Buy the parts on PartLark

Open the [ESP32 capacitive soil moisture monitor parts list on PartLark](https://partlark.xyz/projects/3escdn92zz/esp32-capacitive-soil-moisture-monitor-with-two-point-calibr) to compare offers for every part, or pick the parts one by one:

- 1 × [ESP32-WROOM-32E DevKit](https://partlark.xyz/p/c-esp32-wroom-32e-development-boards-7adcc435be) - Classic ESP32 development board with USB-C data, fitted male headers and exposed 3V3, GND, IO21, IO22 and IO34. Exclude bare modules and C3/S3 boards.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Only the five-hole groups are needed.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [USB data cable](https://partlark.xyz/p/c-usb-type-a-to-usb-type-c-data-cable-2d00ae1b77) - USB-A host to USB-C DevKit. Reuse a matching data cable if your ports differ.
- 1 × [HW-390](https://partlark.xyz/p/c-capacitive-soil-moisture-sensor-hw-390-4f3bad7bdb) - Capacitive analog probe rated for 3.3 V operation with AO and 2.54 mm male pins or included adapter to male pins. Check connector before buying.

More builds: [PartLark projects](https://partlark.xyz/projects).
