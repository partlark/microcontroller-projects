# Arduino Uno R3 · Parking distance display

[All builds](../README.md) · [Parts and variants](BOM.md) · [BOM CSV](BOM.csv) · [Source](Parking/Parking.ino) · [Full-size schematic](wiring.svg)
**Parts list and prices on PartLark:** [Arduino Uno R3 · Parking distance display on PartLark](https://partlark.xyz/projects/t5tn7euc9g/arduino-uno-parking-distance-display-with-ultrasonic-sensor)


Build a model parking bay that remembers a stopping point you teach it. A four-digit readout shows the median of three ultrasonic measurements. Three LEDs distinguish the far, approach and stop zones. This tabletop demonstrator cannot be relied on for vehicle manoeuvres.

## 1. Prepare the parts

Check the [PartLark BOM](BOM.md) before starting. Also bring a cardboard model bay, stiff target card, ruler and tape. Use a computer with a USB data port. Check that the headers are soldered and disconnect power before wiring.

## 2. Connect the circuit

![Parking distance display circuit showing controller, power, ground and signals](wiring.svg)

Run one controller ground to a common breadboard rail and label the logic supply rail. Bridge any breaks in the rails after checking continuity. Use male-to-male links for socket-to-breadboard connections and female sockets on module pins. Each normally open switch connects its signal to common ground when pressed. Put its two legs in independent breadboard rows. Use the module labels. Give each LED its own 330 Ω series resistor. Its cathode (flat side, usually the shorter lead) connects to ground. 

| From | Connect to |
|---|---|
| Uno 5V | TM1637 VCC and HC-SR04 VCC |
| Uno GND | All logic grounds and switch returns |
| D2 | TM1637 CLK |
| D3 | TM1637 DIO |
| D4 | HC-SR04 TRIG |
| D5 | HC-SR04 ECHO |
| D6 | R1 → red LED anode |
| D7 | R2 → yellow LED anode |
| D8 | R3 → green LED anode |
| D9 | S1 set stop |

## 3. Assemble the hardware

1. Stand the HC-SR04 upright at the rear of a model bay. Position the two transducers beyond the edge of the base so that the floor does not reflect directly into them.
2. Place the display at eye level behind the sensor. Arrange the red, yellow and green lights vertically. Put the set key beside the display so pressing it does not interrupt the beam.
3. Slide a broad, vertical target along a ruler. Measure from the transducer faces. Keep the target perpendicular and leave a clear path for the returning echo.

## 4. Load the firmware

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). Install Arduino AVR Boards in Boards Manager and select **Arduino Uno**.
2. In Library Manager install [TM1637 by Avishay Orpaz](https://github.com/avishorp/TM1637), which supplies TM1637Display.h.
3. Open [Parking.ino](Parking/Parking.ino) in its own folder. Connect the Uno using USB, select the port, click Verify and then Upload. If uploading fails, close other programs using that serial port.

## 5. Test, calibrate and troubleshoot

1. The stored threshold appears for 1.2 seconds. With unused EEPROM the default is 15 cm. A target at 45 cm lights green, 25 cm lights yellow and 12 cm lights red.
2. Hold a card at 20 cm. Hold S1 until dashes flash, then release. Reset the Uno to check that it recalls approximately 20. The acceptance range for teaching is 8–100 cm.
3. Test the three zones again. Red extends through the threshold, yellow covers the next 15 cm and green covers the remainder. Allow for a centimetre or two of variation. If no valid majority returns, expect dashes and all lamps off.
4. If readings jump, check for a reflective desk edge and separate TRIG from ECHO. Small or angled targets can disappear. Do not interpret a missing reading as clearance.

## Project inspiration

[DIY Arduino Based Car Parking Assistant](https://www.instructables.com/DIY-Arduino-Based-Car-Parking-Assistant/) on Instructables inspired this build. Follow the circuit and firmware in this folder together.

## Buy the parts on PartLark

Open the [Arduino Uno R3 · Parking distance display parts list on PartLark](https://partlark.xyz/projects/t5tn7euc9g/arduino-uno-parking-distance-display-with-ultrasonic-sensor) to compare offers for every part, or pick the parts one by one:

- 1 × [Uno R3 compatible board](https://partlark.xyz/p/c-atmega328p-uno-r3-development-boards-06e098401a) - 5 V, 16 MHz ATmega328P with USB-B and female sockets. Select the classic Uno layout.
- 1 × [USB-A to USB-B](https://partlark.xyz/p/c-usb-type-a-to-usb-type-b-data-cable-d10ad4746c) - Data cable for the specified Uno. Skip if supplied with the board.
- 1 × [TM1637 display](https://partlark.xyz/p/c-tm1637-4-digit-seven-segment-display-module-8a69ba8dcc) - 5 V four-digit module with CLK, DIO, GND and VCC. Fitted headers.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Check the power rails for breaks.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [Male-to-male leads](https://partlark.xyz/p/c-male-to-male-dupont-jumper-wires-65-pcs-3cf18c916f) - One 65-piece pack for breadboard links.
- 1 × [Red LED](https://partlark.xyz/p/c-5mm-red-through-hole-led-7b16334790) - 5 mm through-hole indicator, standard low-current operation with external resistor.
- 1 × [Green LED](https://partlark.xyz/p/c-f5-5mm-green-through-hole-led-7b5b908f1f) - 5 mm through-hole indicator, standard low-current operation with external resistor.
- 1 × [Yellow LED](https://partlark.xyz/p/c-5mm-clear-lens-yellow-led-long-leg-048ecfeb67) - 5 mm through-hole indicator, standard low-current operation with external resistor.
- 3 × [330 Ω resistor](https://partlark.xyz/p/c-1-4w-1-metal-film-resistor-204411d85b) - Select 330R, ¼ W axial, one per LED. Check pack quantity.
- 1 × [HC-SR04](https://partlark.xyz/p/c-hc-sr04-modules-9b3836e1da) - 5 V four-pin TRIG and ECHO version.
- 1 × [Momentary pushbutton](https://partlark.xyz/p/c-through-hole-2-pin-6x6x5mm-tactile-switch-9efbadc5e6) - Normally open 2-pin through-hole, 6 × 6 mm. Check pin pitch.

More builds: [PartLark projects](https://partlark.xyz/projects).
