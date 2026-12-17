"""Live polar view. Run python sweep.py PORT [physical_degrees_per_command]."""
import math
import sys
import tkinter as tk
import serial

port = serial.Serial(sys.argv[1], 115200, timeout=0)
gain = float(sys.argv[2]) if len(sys.argv)>2 else 1.0
root = tk.Tk()
root.title("PartLark • ultrasonic sweep")
canvas = tk.Canvas(root,width=880,height=500,bg="#092534")
canvas.pack()
for radius in (100,200,300,400):
    canvas.create_arc(440-radius,455-radius,440+radius,455+radius,
                      start=0,extent=180,style=tk.ARC,outline="#447180")
    canvas.create_text(440+radius,470,text=f"{radius//2} cm",fill="white")
label=canvas.create_text(25,24,anchor="w",fill="white",font=("Helvetica",14))
buffer=bytearray()

def refresh():
    buffer.extend(port.read(4096))
    while b"\n" in buffer:
        row, _, rest = buffer.partition(b"\n")
        buffer[:] = rest
        try:
            angle, cm = map(int,row.split(b","))
        except ValueError:
            continue
        if not (30<=angle<=150 and 0<=cm<=200):
            continue
        rad=math.radians(90+(angle-90)*gain)
        dx,dy=math.cos(rad),-math.sin(rad)
        canvas.delete("beam")
        canvas.create_line(440,455,440+400*dx,455+400*dy,fill="#58f3ad",tags="beam")
        tag=f"p{angle}"
        canvas.delete(tag)
        if cm:
            x,y=440+2*cm*dx,455+2*cm*dy
            canvas.create_oval(x-4,y-4,x+4,y+4,fill="#ffc569",tags=tag)
        canvas.itemconfig(label,text=f"Command {angle}°     "+(f"{cm} cm" if cm else "No echo"))
    root.after(25,refresh)

try:
    refresh()
    root.mainloop()
finally:
    port.close()
