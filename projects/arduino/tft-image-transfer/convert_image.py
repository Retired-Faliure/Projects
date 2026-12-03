
from PIL import Image
import serial
import time
import struct

# Change this to your Arduino COM port
PORT = "COM5"
BAUD = 115200

WIDTH = 240
HEIGHT = 320

IMAGE = "photo.jpg"

# Convert image to RGB
img = Image.open(IMAGE).convert("RGB")
img = img.resize((WIDTH, HEIGHT))

print("Connecting to Arduino...")

ser = serial.Serial(PORT, BAUD, timeout=5)
time.sleep(2)

# Wait for Arduino READY message
while True:
    line = ser.readline().decode(
        errors="ignore"
    ).strip()

    print(line)

    if line == "READY":
        break

print("Starting image transfer...")

ser.write(b'S')

for y in range(HEIGHT):

    pixels = []

    for x in range(WIDTH):

        r, g, b = img.getpixel((x, y))

        # RGB888 to RGB565
        color = (
            ((r & 0xF8) << 8) |
            ((g & 0xFC) << 3) |
            (b >> 3)
        )

        pixels.append(color)

    # Send one row in little-endian format
    data = struct.pack(
        '<240H',
        *pixels
    )

    ser.write(data)

    # Wait for row acknowledgement
    response = ser.read(1)

    if response != b'K':
        print("Transfer error at row:", y)
        ser.close()
        raise SystemExit

    if y % 20 == 0:
        print(f"Rendering: {y}/320")

print("Image transfer completed!")

ser.close()

