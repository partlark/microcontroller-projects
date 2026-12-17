# Raspberry Pi Pico · USB media console

[All builds](../README.md) · [Parts and variants](BOM.md) · [BOM CSV](BOM.csv) · [Source](code.py) · [Full-size schematic](wiring.svg)
**Parts list and prices on PartLark:** [Raspberry Pi Pico · USB media console on PartLark](https://partlark.xyz/projects/vxyhsbpx46/raspberry-pi-pico-usb-media-console-with-rotary-encoder-and)


Turn a Pico into a USB media controller. A rotary encoder changes volume, its push switch toggles mute and three dedicated keys operate playback. The OLED shows the last command sent. A 35 ms debounce filter suppresses duplicate switch events. No background app is needed.

## 1. Prepare the parts

Check the [PartLark BOM](BOM.md) before starting. Also bring a stiff faceplate, mounting tape, knob and a computer that accepts USB media controls. Use a computer with a USB data port. Check that the headers are soldered and disconnect power before wiring.

## 2. Connect the circuit

![USB media console circuit showing controller, power, ground and signals](wiring.svg)

Keep the Pico beside the breadboard and attach sockets to its male header pins. Run one controller ground to a common breadboard rail and label the logic supply rail. Bridge any breaks in the rails after checking continuity. Use male-to-male links for socket-to-breadboard connections and female sockets on module pins. Each normally open switch connects its signal to common ground when pressed. Put its two legs in independent breadboard rows. Use the module labels. Pico numbers in parentheses are physical header pins. Keep VBUS and VSYS off the sensor rail. 

| From | Connect to |
|---|---|
| 3V3 OUT (36) | OLED VCC and encoder + |
| GND (38) | All module grounds and switch returns |
| GP4 (6) | OLED SDA |
| GP5 (7) | OLED SCL |
| GP10 (14) | Encoder CLK |
| GP11 (15) | Encoder DT |
| GP12 (16) | Encoder SW |
| GP13 (17) | S1 previous |
| GP14 (19) | S2 play or pause |
| GP15 (20) | S3 next |

## 3. Assemble the hardware

1. Lay out PREV, PLAY and NEXT in a line below the OLED. Put the encoder on the right with room to press the shaft. Keep the Pico USB socket accessible.
2. Test the switch pins with a continuity meter. Each key should connect only its own signal to ground while held. The encoder has its own SW contact and shares the same ground.
3. Fasten the encoder by its threaded bushing if supplied. Support the PCB while fitting the knob. Label the controls after confirming the dial direction.

## 4. Load the firmware

1. Download the stable [CircuitPython UF2 for the original Pico](https://circuitpython.org/board/raspberry_pi_pico/). Hold BOOTSEL while connecting USB and release it when RPI-RP2 mounts. Drop the UF2 onto that drive. Wait for CIRCUITPY.
2. Download the [CircuitPython library bundle](https://circuitpython.org/libraries) for the installed major version. Copy `adafruit_ssd1306.mpy`, `adafruit_framebuf.mpy`, `adafruit_bus_device/`, `adafruit_register/` and `adafruit_hid/` into CIRCUITPY/lib. Keep package directories intact. If an older framebuffer asks for font5x8.bin, use the matching file from [Adafruit Framebuf](https://github.com/adafruit/Adafruit_CircuitPython_framebuf) at the drive root.
3. Back up any existing code.py. Copy [code.py](code.py) to the CIRCUITPY root. CircuitPython runs it on save. If the screen stays dark, open the USB serial console, check the traceback and confirm the SSD1306 address is 0x3C. For 0x3D edit the display constructor.

## 5. Test, calibrate and troubleshoot

1. Connect the Pico to your own computer, lower the listening volume and open a media player with a playlist. Check that the display says **Ready**.
2. Turn the dial a single detent. Compare the OLED command with the computer's volume indicator. If clockwise lowers volume, swap GP10 and GP11 in the encoder constructor. Press the shaft twice to mute and unmute.
3. Tap the three keys. Each should send one command per press. Hold PLAY for a second to check that it toggles only once. If a key double-triggers, increase the debounce interval from 0.035 to 0.060 seconds.
4. If the screen updates but playback does not change, try a different media player and check which app owns media focus. The display reports outgoing commands and cannot read host volume.

## Project inspiration

[MacroPad Macro Keyboard](https://www.instructables.com/MacroPad-Macro-Keyboard/) on Instructables inspired this build. Follow the circuit and firmware in this folder together.

## Buy the parts on PartLark

Open the [Raspberry Pi Pico · USB media console parts list on PartLark](https://partlark.xyz/projects/vxyhsbpx46/raspberry-pi-pico-usb-media-console-with-rotary-encoder-and) to compare offers for every part, or pick the parts one by one:

- 1 × [Raspberry Pi Pico](https://partlark.xyz/p/c-raspberry-pi-pico-development-boards-41af1ac446) - Original RP2040 Pico, Micro-USB. Choose fitted male headers or solder two 20-pin strips before assembly.
- 1 × [Micro-USB data cable](https://partlark.xyz/p/c-usb-type-a-to-micro-usb-data-cable-2f5687b23f) - USB-A host to Pico Micro-B. Must carry data.
- 1 × [0.96″ SSD1306 OLED](https://partlark.xyz/p/c-0-96-inch-128x64-ssd1306-oled-display-module-white-d0fc1dcfad) - 128×64 white, four-pin I²C, 3.3 V operation and pull-ups, fitted headers. Skip SPI and SH1106.
- 1 × [400-point breadboard](https://partlark.xyz/p/c-400-hole-solderless-breadboard-e58a571cfb) - Solderless, 2.54 mm. Check the power rails for breaks.
- 1 × [Male-to-female leads](https://partlark.xyz/p/c-21cm-male-to-female-jumper-wires-30-pcs-7bc247e2f7) - One 30-piece set, 2.54 mm sockets. Keep leads together and short.
- 1 × [Male-to-male leads](https://partlark.xyz/p/c-male-to-male-dupont-jumper-wires-65-pcs-3cf18c916f) - One 65-piece pack for breadboard links.
- 1 × [KY-040 rotary encoder](https://partlark.xyz/p/c-ky-040-360-degree-rotary-encoder-module-7628e56a20) - Five pins including push switch. Select a 3.3 V compatible version with pull-ups.
- 3 × [Momentary pushbutton](https://partlark.xyz/p/c-through-hole-2-pin-6x6x5mm-tactile-switch-9efbadc5e6) - Normally open 2-pin through-hole, 6 × 6 mm. Check pin pitch.

More builds: [PartLark projects](https://partlark.xyz/projects).
