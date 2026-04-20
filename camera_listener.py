import cv2
import serial
from datetime import datetime
import time

# ====== CONFIG ======
PORT = "COM3"   # change this (Mac: /dev/tty.usbmodemXXX)
BAUD = 115200

# ====== SETUP ======
ser = serial.Serial(PORT, BAUD, timeout=1)
time.sleep(2)

cap = cv2.VideoCapture(0)

print("Listening for Arduino commands...")

# ====== LOOP ======
while True:
    if ser.in_waiting:
        msg = ser.readline().decode(errors="ignore").strip()
        print("Arduino:", msg)

        # ===== CAPTURE IMAGE =====
        if msg == "CAPTURE":
            ret, frame = cap.read()
            if ret:
                filename = f"capture_{datetime.now().strftime('%Y%m%d_%H%M%S')}.png"
                cv2.imwrite(filename, frame)
                print("Saved:", filename)

        # ===== STOP SYSTEM =====
        elif msg == "STOPPED":
            print("System halted by device")
            break

cap.release()
ser.close()