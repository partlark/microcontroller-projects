# Arduino Uno R3 · Two-player reaction timer

[All builds](../README.md) · [Parts and variants](BOM.md) · [BOM CSV](BOM.csv) · [Source](Duel/Duel.ino) · [Full-size schematic](wiring.svg)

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
