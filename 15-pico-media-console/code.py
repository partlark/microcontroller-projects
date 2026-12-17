"""Raspberry Pi Pico USB media keys. Save as code.py."""
import time
import board
import busio
import digitalio
import rotaryio
import usb_hid
import adafruit_ssd1306
from adafruit_hid.consumer_control import ConsumerControl
from adafruit_hid.consumer_control_code import ConsumerControlCode as Key

bus = busio.I2C(board.GP5, board.GP4, frequency=100000)
screen = adafruit_ssd1306.SSD1306_I2C(128, 64, bus, addr=0x3C)
dial = rotaryio.IncrementalEncoder(board.GP10, board.GP11)
media = ConsumerControl(usb_hid.devices)
keys = [(board.GP12, Key.MUTE, "Mute toggle"),
        (board.GP13, Key.SCAN_PREVIOUS_TRACK, "Previous"),
        (board.GP14, Key.PLAY_PAUSE, "Play / pause"),
        (board.GP15, Key.SCAN_NEXT_TRACK, "Next")]
buttons = []
for pin, _, _ in keys:
    button = digitalio.DigitalInOut(pin)
    button.switch_to_input(pull=digitalio.Pull.UP)
    buttons.append(button)

def draw(label):
    screen.fill(0)
    screen.text("PICO / MEDIA", 0, 0, 1)
    screen.line(0, 13, 127, 13, 1)
    screen.text(label, 0, 25, 1)
    screen.text("PREV  PLAY  NEXT", 0, 52, 1)
    screen.show()

draw("Ready")
last = dial.position
raw = [b.value for b in buttons]
stable = raw[:]
changed = [0.0] * len(buttons)
while True:
    now = time.monotonic()
    action = None
    current = dial.position
    delta = current - last
    last = current
    if delta:
        key = Key.VOLUME_INCREMENT if delta > 0 else Key.VOLUME_DECREMENT
        for _ in range(min(abs(delta), 6)):
            media.send(key)
        action = "Volume +" if delta > 0 else "Volume -"
    for i, button in enumerate(buttons):
        v = button.value
        if v != raw[i]:
            raw[i] = v
            changed[i] = now
        if now - changed[i] >= 0.035 and stable[i] != v:
            stable[i] = v
            if not v:
                media.send(keys[i][1])
                action = keys[i][2]
    if action:
        draw(action)
    time.sleep(0.005)
