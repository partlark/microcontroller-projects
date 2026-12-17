# Arduino Uno R3 · Calibrated tabletop scale

[All builds](../README.md) · [Parts and variants](BOM.md) · [BOM CSV](BOM.csv) · [Source](Scale/Scale.ino) · [Full-size schematic](wiring.svg)
**Parts list and prices on PartLark:** [Arduino Uno R3 · Calibrated tabletop scale on PartLark](https://partlark.xyz/projects/nmhzkppqkb/arduino-uno-hx711-tabletop-scale-with-load-cell-and-eeprom-c)


Build a gram scale with a floating pan, a strain-gauge bridge and a 24-bit converter. One key subtracts the container and the other saves a reference calibration. The scale boots with an automatic tare and keeps its calibration in EEPROM. Use for hobby comparisons only.

## 1. Prepare the parts

Check the [PartLark BOM](BOM.md) before starting. Also bring two rigid plates, matching machine screws and spacers, a verified 200 g mass, a second check mass and soldering tools for bare leads. Use a computer with a USB data port. Check that the headers are soldered and disconnect power before wiring.

## 2. Connect the circuit

![Calibrated tabletop scale circuit showing controller, power, ground and signals](wiring.svg)

Run one controller ground to a common breadboard rail and label the logic supply rail. Bridge any breaks in the rails after checking continuity. Use male-to-male links for socket-to-breadboard connections and female sockets on module pins. Each normally open switch connects its signal to common ground when pressed. Put its two legs in independent breadboard rows. Use the module labels. 

| From | Connect to |
|---|---|
| Uno 5V | TM1637 VCC and HX711 VCC |
| Uno GND | All logic grounds and switch returns |
| D2 | TM1637 CLK |
| D3 | TM1637 DIO |
| D4 | HX711 DT or DOUT |
| D5 | HX711 SCK |
| D6 | S1 tare |
| D7 | S2 calibrate |
| HX711 E+ and E− | Bridge EXC+ and EXC− respectively |
| HX711 A+ and A− | Bridge SIG+ and SIG− respectively |

## 3. Assemble the hardware

1. Identify the fixed and loaded ends of the bar from its drawing. Bolt the fixed end to the base through spacers. Bolt the pan to the opposite end with spacers above the bar. Leave the thin centre section free. Screws must not bottom out or touch the other plate.
2. Confirm that pressing lightly on the pan produces no contact with the base. Route the wire bundle off the fixed end and secure it to the base. Allow the bar to flex without tugging the cables.
3. Solder the four bridge leads to the HX711 according to their functions. Use the supplier's bridge sheet since lead colours vary. Keep these wires short. Use a single-supply 5 V breakout, channel A, gain 128. Leave B inputs open.
4. Keep the combined weight of the pan, fixtures and sample within the 1 kg rating. Taring changes the displayed zero only.

## 4. Load the firmware

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). Install Arduino AVR Boards in Boards Manager and select **Arduino Uno**.
2. In Library Manager install [TM1637 by Avishay Orpaz](https://github.com/avishorp/TM1637), which supplies TM1637Display.h. Install [HX711 Arduino Library by Bogdan Necula](https://github.com/bogde/HX711) as well.
3. Open [Scale.ino](Scale/Scale.ino) in its own folder. Connect the Uno using USB, select the port, click Verify and then Upload. If uploading fails, close other programs using that serial port.

## 5. Test, calibrate and troubleshoot

1. Power up with the empty pan fitted. Wait five seconds. On first use, dashes indicate that calibration is missing. Open Serial Monitor at 115200 baud and allow another startup tare after any reset.
2. Hold TARE for one second with the pan empty. Wait for **Tared** and release. Place a known 200 g mass in the centre. Wait for settling and hold CAL until **Saved counts per gram** appears. Change `known` before compiling if using another mass.
3. Remove the mass. Confirm a return near zero, then use an independent test mass, for example 100 g. Repeat at each corner and record deviations. Large corner differences suggest flex or contact under the pan.
4. Reboot with the empty pan. Check the same mass again. Calibration survives a reset. Place a container on the pan and press TARE to subtract it. Never press CAL without the intended reference mass.
5. Persistent dashes can indicate a missing HX711, zero calibration or display overflow. Check DOUT/SCK and the bridge wiring. If fitting a different load cell, repeat calibration.

## Project inspiration

[Arduino Load Cell / Scale](https://www.instructables.com/Arduino-Load-Cell-Scale/) on Instructables inspired this build. Follow the circuit and firmware in this folder together.

## Buy the parts on PartLark

Open the [Arduino Uno R3 · Calibrated tabletop scale parts list on PartLark](https://partlark.xyz/projects/nmhzkppqkb/arduino-uno-hx711-tabletop-scale-with-load-cell-and-eeprom-c) to compare offers for every part, or pick the parts one by one:

- 1 × [Uno R3 compatible board](https://partlark.xyz/p/c-atmega328p-uno-r3-development-boards-06e098401a) - 5 V, 16 MHz ATmega328P with USB-B and female sockets. Select the classic Uno layout.
- 1 × [USB-A to USB-B](https://partlark.xyz/p/c-usb-type-a-to-usb-type-b-data-cable-d10ad4746c) - Data cable for the specified Uno. Skip if supplied with the board.
- 1 × [TM1637 display](https://partlark.xyz/p/c-tm1637-4-digit-seven-segment-display-module-8a69ba8dcc) - 5 V four-digit module with CLK, DIO, GND and VCC. Fitted headers.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Check the power rails for breaks.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [Male-to-male leads](https://partlark.xyz/p/c-male-to-male-dupont-jumper-wires-65-pcs-3cf18c916f) - One 65-piece pack for breadboard links.
- 1 × [1 kg load cell and HX711](https://partlark.xyz/p/c-weighing-pressure-sensor-with-hx711-ad-module-12d3ff68eb) - Choose 1 kg four-wire full-bridge straight bar plus 5 V HX711 board. Confirm both pieces are included.
- 2 × [Momentary pushbutton](https://partlark.xyz/p/c-through-hole-2-pin-6x6x5mm-tactile-switch-9efbadc5e6) - Normally open 2-pin through-hole, 6 × 6 mm. Check pin pitch.

More builds: [PartLark projects](https://partlark.xyz/projects).
