# Arduino Uno R3 · Parking distance display

[All builds](../README.md) · [Parts and variants](BOM.md) · [BOM CSV](BOM.csv) · [Source](Parking/Parking.ino) · [Full-size schematic](wiring.svg)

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
