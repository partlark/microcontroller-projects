# Raspberry Pi Pico · Plant and climate logger

[All builds](../README.md) · [Parts and variants](BOM.md) · [BOM CSV](BOM.csv) · [Source](code.py) · [Full-size schematic](wiring.svg)
**Parts list and prices on PartLark:** [Raspberry Pi Pico · Plant and climate logger on PartLark](https://partlark.xyz/projects/bgfk6feegn/raspberry-pi-pico-plant-and-climate-logger-with-bme280-soil)


Record soil moisture, air temperature, relative humidity and pressure with one Pico. A button switches OLED pages, a red lamp flags dry soil and a desktop script appends timestamped measurements to a new CSV. The dashboard runs independently of the computer once powered. Long-term storage happens on the computer.

## 1. Prepare the parts

Check the [PartLark BOM](BOM.md) before starting. Also bring dry and watered soil samples, a pot, a waterproof tray, tape and a computer for logging. Use a computer with a USB data port. Check that the headers are soldered and disconnect power before wiring.

## 2. Connect the circuit

![Plant and climate logger circuit showing controller, power, ground and signals](wiring.svg)

Keep the Pico beside the breadboard and attach sockets to its male header pins. Run one controller ground to a common breadboard rail and label the logic supply rail. Bridge any breaks in the rails after checking continuity. Use male-to-male links for socket-to-breadboard connections and female sockets on module pins. Each normally open switch connects its signal to common ground when pressed. Put its two legs in independent breadboard rows. Use the module labels. Pico numbers in parentheses are physical header pins. Keep VBUS and VSYS off the sensor rail. Give each LED its own 330 Ω series resistor. Its cathode (flat side, usually the shorter lead) connects to ground. 

| From | Connect to |
|---|---|
| 3V3 OUT (36) | OLED VCC and BME280 VCC and probe VCC |
| GND (38) | All module grounds and switch returns |
| GP4 (6) | OLED SDA and BME280 SDA |
| GP5 (7) | OLED SCL and BME280 SCL |
| GP26 (31) | Probe AO |
| GP14 (19) | S1 page |
| GP15 (20) | R1 → red LED anode |

## 3. Assemble the hardware

1. Keep the OLED and controller in a dry zone above a drip tray. Mount the BME280 in free air, away from the Pico regulator and splashes. Use a four-pin breakout set to 0x76. If yours uses 0x77, change the address in the code.
2. Place the moisture probe at a repeatable depth. Mark the soil line well below the connector and exposed electronics. Use only a 3.3 V compatible probe with output within 0–3.3 V.
3. Mount the page button and red LED where you can reach them without disturbing the pot. Turn the probe cable down into a drip loop below the board.

## 4. Load the firmware

1. Download the stable [CircuitPython UF2 for the original Pico](https://circuitpython.org/board/raspberry_pi_pico/). Hold BOOTSEL while connecting USB and release it when RPI-RP2 mounts. Drop the UF2 onto that drive. Wait for CIRCUITPY.
2. Download the [CircuitPython library bundle](https://circuitpython.org/libraries) for the installed major version. Copy `adafruit_ssd1306.mpy`, `adafruit_framebuf.mpy`, `adafruit_bus_device/`, `adafruit_register/` and `adafruit_bme280/` into CIRCUITPY/lib. Keep package directories intact. If an older framebuffer asks for font5x8.bin, use the matching file from [Adafruit Framebuf](https://github.com/adafruit/Adafruit_CircuitPython_framebuf) at the drive root.
3. Back up any existing code.py. Copy [code.py](code.py) to the CIRCUITPY root. CircuitPython runs it on save. If the screen stays dark, open the USB serial console, check the traceback and confirm the SSD1306 address is 0x3C. For 0x3D edit the display constructor.

The companion [capture.py](capture.py) runs on the computer. Its command is in the test procedure.

## 5. Test, calibrate and troubleshoot

1. Leave DRY and WET as None initially. The soil page shows raw ADC counts. Take three readings in dry potting mix, then three in evenly watered, drained mix at the same depth. Record the middle value for each sample.
2. Replace DRY and WET in code.py with those integers. Saving restarts the script. It accepts either polarity and requires at least 2,000 counts between readings. The result is a relative index. Dry should approach 0%, wet 100%.
3. The red lamp lights at 30% or below and clears at 40% or above. Tap the button to inspect temperature, humidity and pressure. A frozen display can indicate a disconnected I²C sensor. Inspect the serial console for a traceback.
4. For a CSV, install Python 3 and `python -m pip install pyserial` on the computer. Close any serial console. From this folder run `python capture.py COM5 plant.csv` using the actual port. Use a new filename each run. Wait up to a minute for the first row. Press Ctrl+C to finish.
5. Check the UTC timestamp, elapsed seconds, air readings, raw ADC and index columns. For a short trial set INTERVAL to 5 and check three rows, then restore 60. The script flushes each row to the host. Unplugging or closing the program stops logging.

## Project inspiration

[Logging Capacitive Soil Moisture Sensor](https://www.instructables.com/Logging-Capacitive-Soil-Moisture-Sensor/) on Instructables inspired this build. Follow the circuit and firmware in this folder together.

## Buy the parts on PartLark

Open the [Raspberry Pi Pico · Plant and climate logger parts list on PartLark](https://partlark.xyz/projects/bgfk6feegn/raspberry-pi-pico-plant-and-climate-logger-with-bme280-soil) to compare offers for every part, or pick the parts one by one:

- 1 × [Raspberry Pi Pico](https://partlark.xyz/p/c-raspberry-pi-pico-development-boards-41af1ac446) - Original RP2040 Pico, Micro-USB. Choose fitted male headers or solder two 20-pin strips before assembly.
- 1 × [Micro-USB data cable](https://partlark.xyz/p/c-usb-type-a-to-micro-usb-data-cable-2f5687b23f) - USB-A host to Pico Micro-B. Must carry data.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Check the power rails for breaks.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [Male-to-male leads](https://partlark.xyz/p/c-male-to-male-dupont-jumper-wires-65-pcs-3cf18c916f) - One 65-piece pack for breadboard links.
- 1 × [BME280](https://partlark.xyz/p/c-bme280-modules-2a795a7929) - 3.3 V I²C breakout with humidity. Select BME280 explicitly, even if the listing title also mentions BMP280.
- 1 × [HW-390](https://partlark.xyz/p/c-capacitive-soil-moisture-sensor-hw-390-4f3bad7bdb) - Capacitive analog probe rated for 3.3 V operation with AO and 2.54 mm male pins or included adapter to male pins. Check connector before buying.
- 1 × [Momentary pushbutton](https://partlark.xyz/p/c-through-hole-2-pin-6x6x5mm-tactile-switch-9efbadc5e6) - Normally open 2-pin through-hole, 6 × 6 mm. Check pin pitch.
- 1 × [Red LED](https://partlark.xyz/p/c-5mm-red-through-hole-led-7b16334790) - 5 mm through-hole indicator, standard low-current operation with external resistor.
- 1 × [330 Ω resistor](https://partlark.xyz/p/c-1-4w-1-metal-film-resistor-204411d85b) - Select 330R, ¼ W axial, one per LED. Check pack quantity.

More builds: [PartLark projects](https://partlark.xyz/projects).
