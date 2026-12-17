# Arduino Uno R3 · Two-player reaction timer

[All builds](../README.md) · [Parts and variants](BOM.md) · [BOM CSV](BOM.csv) · [Source](Duel/Duel.ino) · [Full-size schematic](wiring.svg)
**Parts list and prices on PartLark:** [Arduino Uno R3 · Two-player reaction timer on PartLark](https://partlark.xyz/projects/rch5u2s3ad/arduino-uno-two-player-reaction-timer-game-with-tm1637-score)


Build a two-player reflex console with a random start delay, separate player lamps, a false-start rule and a score display. Both player inputs are sampled from the same ATmega328P port in one read, so simultaneous presses in one sample are treated as a draw.

## 1. Prepare the parts

Check the [PartLark BOM](BOM.md) before starting. Also bring a cardboard control panel, labels and two sets of button leads. Use a computer with a USB data port. Check that the headers are soldered and disconnect power before wiring.

## 2. Connect the circuit

![Two-player reaction timer circuit showing controller, power, ground and signals](wiring.svg)

Run one controller ground to a common breadboard rail and label the logic supply rail. Bridge any breaks in the rails after checking continuity. Use male-to-male links for socket-to-breadboard connections and female sockets on module pins. Each normally open switch connects its signal to common ground when pressed. Put its two legs in independent breadboard rows. Use the module labels. Give each LED its own 330 Ω series resistor. Its cathode (flat side, usually the shorter lead) connects to ground. 

| From | Connect to |
|---|---|
| Uno 5V | TM1637 VCC |
| Uno GND | All logic grounds and switch returns |
| D2 | TM1637 CLK |
| D3 | TM1637 DIO |
| D6 | R1 → red LED anode |
| D7 | R2 → yellow LED anode |
| D8 | R3 → green LED anode |
| D9 | S1 player 1 |
| D10 | S2 player 2 |
| D11 | S3 start |

## 3. Assemble the hardware

1. Lay out a 30 cm wide panel. Position player 1 on the left with the red lamp and player 2 on the right with the green lamp. Place the yellow start light at the centre, visible to both players.
2. Label the middle button START. Fit both player switches so they travel freely and have comparable resistance. For an initial bench test, mount all three directly on the breadboard.
3. Arrange the display above the start light. Use the specified Uno R3 because the code reads the AVR PINB register directly. Changing the player pins requires a matching register change.

## 4. Load the firmware

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software/). Install Arduino AVR Boards in Boards Manager and select **Arduino Uno**.
2. In Library Manager install [TM1637 by Avishay Orpaz](https://github.com/avishorp/TM1637), which supplies TM1637Display.h.
3. Open [Duel.ino](Duel/Duel.ino) in its own folder. Connect the Uno using USB, select the port, click Verify and then Upload. If uploading fails, close other programs using that serial port.

## 5. Test, calibrate and troubleshoot

1. At idle the left two digits show P1 points and the right two show P2. Release both player keys, then press and release START. The blank display marks a random 1.5–4.5 second wait.
2. Press P1 before yellow. Red should light with dashes and no score change. Release and start a fresh round. This time wait for yellow and press P2. Green marks the winner, and the number is elapsed milliseconds for 2.4 seconds.
3. The next score should be 0001. No input within five seconds or both keys sampled together produces dashes without a point. Scores stop at 99 each and reset on power cycling.
4. A stuck key blocks arming. Check for a permanent short to ground. If a lamp stays dark, check the cathode and resistor. This is a casual game with millisecond resolution, not laboratory timing.

## Project inspiration

[Arduino 2 Player Game](https://www.instructables.com/Arduino-2-player-game/) on Instructables inspired this build. Follow the circuit and firmware in this folder together.

## Buy the parts on PartLark

Open the [Arduino Uno R3 · Two-player reaction timer parts list on PartLark](https://partlark.xyz/projects/rch5u2s3ad/arduino-uno-two-player-reaction-timer-game-with-tm1637-score) to compare offers for every part, or pick the parts one by one:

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
- 3 × [Momentary pushbutton](https://partlark.xyz/p/c-through-hole-2-pin-6x6x5mm-tactile-switch-9efbadc5e6) - Normally open 2-pin through-hole, 6 × 6 mm. Check pin pitch.

More builds: [PartLark projects](https://partlark.xyz/projects).
