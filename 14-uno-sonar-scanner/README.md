# Arduino Uno R3 · Sweeping sonar scanner

[All builds](../README.md) · [Parts and variants](BOM.md) · [BOM CSV](BOM.csv) · [Source](Sonar/Sonar.ino) · [Full-size schematic](wiring.svg)
**Parts list and prices on PartLark:** [Arduino Uno R3 · Sweeping sonar scanner on PartLark](https://partlark.xyz/projects/z26h94axva/arduino-uno-sweeping-sonar-scanner-with-servo-ultrasonic-sen)


Build a rotating ultrasonic scanner with a local distance readout, pause key and a live polar view on a computer. The head moves in three-degree command steps. The desktop app replaces the old return for each angle as the transducer sweeps. This measures sound echoes. The beam is broad and the plotted angles are approximate.

## 1. Prepare the parts

Check the [PartLark BOM](BOM.md) before starting. Also bring a rigid base, lightweight card bracket, tape, servo horn screw, meter, screwdriver and short insulated 22 AWG hookup wire for servo power. Use a computer with a USB data port. Check that the headers are soldered and disconnect power before wiring.

## 2. Connect the circuit

![Sweeping sonar scanner circuit showing controller, power, ground and signals](wiring.svg)

Run one controller ground to a common breadboard rail and label the logic supply rail. Bridge any breaks in the rails after checking continuity. Use male-to-male links for socket-to-breadboard connections and female sockets on module pins. Each normally open switch connects its signal to common ground when pressed. Put its two legs in independent breadboard rows. Use the module labels. The motor supply has its own positive lead. Join only the grounds. Read the supply instructions below before applying power.

| From | Connect to |
|---|---|
| Uno 5V | TM1637 VCC and HC-SR04 VCC |
| Uno GND | All logic grounds and switch returns |
| D2 | TM1637 CLK |
| D3 | TM1637 DIO |
| D4 | HC-SR04 TRIG |
| D5 | HC-SR04 ECHO |
| D7 | S1 pause |
| D9 | SG90 signal, typically orange |
| J1 positive | Servo red and C1 positive only |
| J1 negative | Servo brown, C1 negative and Uno GND |

## 3. Assemble the hardware

1. Fix the servo body to a heavy base. Start with the horn removed. Make a light card cradle for the HC-SR04. Leave a slack loop so wires can move without twisting the sensor.
2. Leave the servo disconnected for a first upload. Confirm the stationary HC-SR04 and display work. Disconnect USB before adding the drive circuit.
3. Use a separate, enclosed 5 V supply through J1. With the jack disconnected from the electronics, verify about +5 V across its marked terminals with a meter. Unplug the adapter. Use short dedicated leads from the terminals to the servo connector, with the capacitor across these leads near the servo. Insulate exposed joints. Use a separate ground lead back to Uno GND. Do not route motor current through the Uno or its breadboard supply rail. Keep J1 positive separate from Uno 5V.
4. For centring, temporarily insert `while (true) delay(1000);` after `head.write(angle);` in setup. Upload, connect the servo supply and let the shaft settle. Disconnect both sources and fit the horn facing forward without turning the shaft. Fit the cradle and retaining screw. Remove the temporary line, upload again and check for free travel. Disconnect power immediately if the motor stalls or the cables bind.

## 4. Load the firmware

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). Install Arduino AVR Boards in Boards Manager and select **Arduino Uno**.
2. In Library Manager install [TM1637 by Avishay Orpaz](https://github.com/avishorp/TM1637), which supplies TM1637Display.h. Also install [Servo by Arduino](https://github.com/arduino-libraries/Servo).
3. Open [Sonar.ino](Sonar/Sonar.ino) in its own folder. Connect the Uno using USB, select the port, click Verify and then Upload. If uploading fails, close other programs using that serial port.

The companion [sweep.py](sweep.py) runs on the computer. Its command is in the test procedure.

## 5. Test, calibrate and troubleshoot

1. Place a large cardboard target 40 cm directly ahead. The display gives centimetres or dashes outside the 2–200 cm software window. Hold S1 briefly to freeze the command angle, then press again to resume. Keep fingers clear of moving parts.
2. Serial Monitor at 115200 baud shows pairs such as `90,40`. A zero distance means no usable echo. The commanded limits are 30 and 150. A servo's physical travel can differ substantially from those numbers.
3. For the live plot, install Python 3 with Tk and run `python -m pip install pyserial`. Close Serial Monitor. In this folder run `python sweep.py COM5` with the actual port, for example `/dev/ttyACM0` on Linux. Orange dots mark echoes and a green line tracks the current command.
4. Mark the two actual end directions on paper. Divide measured sweep by 120. For a 72° sweep run `python sweep.py COM5 0.6`. Use a negative gain if the display is mirrored. Repeat with the card at either side. Each new return replaces the previous point for that angle.
5. Jitter or resets suggest poor servo power or a missing common ground. Verify wiring with both supplies removed. Echoes from the table can be reduced by raising the sensor.

## Project inspiration

[Arduino Radar](https://www.instructables.com/Arduino-Radar-Real-time-Object-Detection-and-Dista/) on Instructables inspired this build. Follow the circuit and firmware in this folder together.

## Buy the parts on PartLark

Open the [Arduino Uno R3 · Sweeping sonar scanner parts list on PartLark](https://partlark.xyz/projects/z26h94axva/arduino-uno-sweeping-sonar-scanner-with-servo-ultrasonic-sen) to compare offers for every part, or pick the parts one by one:

- 1 × [Uno R3 compatible board](https://partlark.xyz/p/c-atmega328p-uno-r3-development-boards-06e098401a) - 5 V, 16 MHz ATmega328P with USB-B and female sockets. Select the classic Uno layout.
- 1 × [USB-A to USB-B](https://partlark.xyz/p/c-usb-type-a-to-usb-type-b-data-cable-d10ad4746c) - Data cable for the specified Uno. Skip if supplied with the board.
- 1 × [TM1637 display](https://partlark.xyz/p/c-tm1637-4-digit-seven-segment-display-module-8a69ba8dcc) - 5 V four-digit module with CLK, DIO, GND and VCC. Fitted headers.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Check the power rails for breaks.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [Male-to-male leads](https://partlark.xyz/p/c-male-to-male-dupont-jumper-wires-65-pcs-3cf18c916f) - One 65-piece pack for breadboard links.
- 1 × [HC-SR04](https://partlark.xyz/p/c-hc-sr04-modules-9b3836e1da) - 5 V four-pin TRIG and ECHO version.
- 1 × [SG90 positional servo](https://partlark.xyz/p/c-sg90-180-9g-micro-servo-3b9ee675a6) - 180° version with horn and screw, rated for 5 V. Exclude continuous rotation.
- 1 × [Regulated 5 V supply](https://partlark.xyz/p/c-5v-2a-ac-dc-power-adapter-ddb891d664) - Use a locally certified enclosed supply, 5 V DC 2 A, centre positive, 5.5 × 2.5 mm. Verify label and connector.
- 1 × [DC jack to screw terminals](https://partlark.xyz/p/c-dc-5-5-2-5-mm-female-screw-terminal-power-adapter-1280db1e16) - Female 5.5 × 2.5 mm. Check output polarity with a meter.
- 1 × [470 µF electrolytic](https://partlark.xyz/p/c-aishi-25v-470uf-aluminum-electrolytic-capacitor-ers1em471f16ot-7c38b29116) - 25 V radial polarised capacitor. Negative stripe to common ground.
- 1 × [Momentary pushbutton](https://partlark.xyz/p/c-through-hole-2-pin-6x6x5mm-tactile-switch-9efbadc5e6) - Normally open 2-pin through-hole, 6 × 6 mm. Check pin pitch.

More builds: [PartLark projects](https://partlark.xyz/projects).
