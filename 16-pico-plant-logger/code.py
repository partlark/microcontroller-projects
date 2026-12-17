"""Raspberry Pi Pico climate logger. Set both endpoints after measuring."""
import time
import board
import analogio
import digitalio
import busio
import adafruit_ssd1306
from adafruit_bme280 import basic

DRY = None
WET = None
INTERVAL = 60
bus = busio.I2C(board.GP5, board.GP4, frequency=100000)
screen = adafruit_ssd1306.SSD1306_I2C(128, 64, bus, addr=0x3C)
sensor = basic.Adafruit_BME280_I2C(bus, address=0x76)
probe = analogio.AnalogIn(board.GP26)
button = digitalio.DigitalInOut(board.GP14)
button.switch_to_input(pull=digitalio.Pull.UP)
lamp = digitalio.DigitalInOut(board.GP15)
lamp.switch_to_output(value=False)

def index(raw):
    if DRY is None or WET is None or abs(WET - DRY) < 2000:
        return None
    return max(0, min(100, round(100 * (raw - DRY) / (WET - DRY))))

def draw(lines):
    screen.fill(0)
    for i, line in enumerate(lines):
        screen.text(line, 0, i*16, 1)
    screen.show()

start = time.monotonic()
next_sample = next_record = start
page = 0
last = True
print("seconds,temp_c,rh_pct,hpa,raw,index_pct")
while True:
    now = time.monotonic()
    if not button.value and last:
        time.sleep(0.035)
        if not button.value:
            page = 1-page
            next_sample = now
    last = button.value
    if now >= next_sample:
        next_sample = now + 2
        raw = sum(probe.value for _ in range(32)) // 32
        pct = index(raw)
        if pct is None or pct >= 40:
            lamp.value = False
        elif pct <= 30:
            lamp.value = True
        t = sensor.temperature
        h = sensor.relative_humidity
        p = sensor.pressure
        if page:
            draw(["AIR", "%.1f C" % t, "%.1f %% RH" % h, "%.1f hPa" % p])
        else:
            draw(["SOIL", "Raw %d" % raw, "Calibrate" if pct is None else "%d %%" % pct,
                  "Check soil" if lamp.value else "GP14 > Air"])
        if now >= next_record:
            print("%d,%.2f,%.2f,%.2f,%d,%s" %
                  (int(now-start), t, h, p, raw, "" if pct is None else str(pct)))
            next_record = now + INTERVAL
    time.sleep(0.025)
