"""Run on the computer with Python 3 and pyserial. Create a new CSV."""
import csv
import datetime
import serial
import sys

with serial.Serial(sys.argv[1], 115200, timeout=2) as port, open(
        sys.argv[2], "x", newline="", encoding="utf-8") as file:
    rows = csv.writer(file)
    rows.writerow(["utc","seconds","temp_c","rh_pct","hpa","raw","index_pct"])
    try:
        while True:
            fields = port.readline().decode("ascii", "ignore").strip().split(",")
            if len(fields) != 6 or not fields[0].isdigit():
                continue
            try:
                for value in fields[1:5]:
                    float(value)
                if fields[-1]:
                    int(fields[-1])
            except ValueError:
                continue
            stamp = datetime.datetime.now(datetime.timezone.utc).isoformat()
            rows.writerow([stamp] + fields)
            file.flush()
            print(stamp, *fields)
    except KeyboardInterrupt:
        pass
