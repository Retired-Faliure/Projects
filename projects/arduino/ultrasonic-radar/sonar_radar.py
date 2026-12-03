
import tkinter as tk
import serial
import math
import time

# Change COM3 to your Arduino's port
PORT = "COM5"
BAUD = 115200
MAX_DISTANCE = 200

ser = serial.Serial(PORT, BAUD, timeout=0)
time.sleep(2)
ser.reset_input_buffer()

root = tk.Tk()
root.title("Arduino Sonar Radar")
root.geometry("850x600")
root.configure(bg="#07111f")

title = tk.Label(
    root, text="SONAR RADAR",
    font=("Consolas", 22, "bold"),
    fg="#55ffbb", bg="#07111f"
)
title.pack(pady=8)

canvas = tk.Canvas(
    root, width=800, height=440,
    bg="#03100f", highlightthickness=0
)
canvas.pack(padx=10, pady=5)

info = tk.Label(
    root, text="Waiting for Arduino...",
    font=("Consolas", 14),
    fg="#55ffbb", bg="#07111f"
)
info.pack(pady=8)

status = tk.Label(
    root, text="Connect the sensor and start scanning",
    font=("Consolas", 12),
    fg="white", bg="#07111f"
)
status.pack()

W, H = 800, 440
CX, CY = W // 2, H - 20
R = 370

# Store the most recent reading for each angle
points = {}
current_angle = 90
current_distance = 400


def draw_radar():
    canvas.delete("all")

    # Distance rings
    for fraction in (0.25, 0.5, 0.75, 1.0):
        radius = R * fraction
        canvas.create_arc(
            CX-radius, CY-radius,
            CX+radius, CY+radius,
            start=0, extent=180,
            style=tk.ARC, outline="#17634e"
        )

        label_distance = int(MAX_DISTANCE * fraction)
        canvas.create_text(
            CX + 8, CY - radius + 12,
            text=f"{label_distance} cm",
            fill="#55bb99", font=("Consolas", 9)
        )

    # Angle lines and labels
    for angle in range(0, 181, 30):
        rad = math.radians(angle)
        x = CX + R * math.cos(rad)
        y = CY - R * math.sin(rad)

        canvas.create_line(
            CX, CY, x, y,
            fill="#124c3d"
        )

        canvas.create_text(
            CX + (R + 18) * math.cos(rad),
            CY - (R + 18) * math.sin(rad),
            text=f"{angle}°",
            fill="#55bb99", font=("Consolas", 10)
        )

    # Plot detected objects
    for angle, distance in points.items():
        if 0 <= distance <= MAX_DISTANCE:
            rad = math.radians(angle)
            radius = R * distance / MAX_DISTANCE
            x = CX + radius * math.cos(rad)
            y = CY - radius * math.sin(rad)

            canvas.create_oval(
                x-5, y-5, x+5, y+5,
                fill="#ff514d", outline="#ff8b70"
            )

    # Current scanning direction
    rad = math.radians(current_angle)
    x = CX + R * math.cos(rad)
    y = CY - R * math.sin(rad)

    canvas.create_line(
        CX, CY, x, y,
        fill="#55ffbb", width=2
    )

    canvas.create_oval(
        CX-5, CY-5, CX+5, CY+5,
        fill="#55ffbb", outline=""
    )


def read_serial():
    global current_angle, current_distance

    try:
        while ser.in_waiting:
            line = ser.readline().decode(
                "utf-8", errors="ignore"
            ).strip()

            parts = line.split(",")

            if len(parts) != 2:
                continue

            angle = int(parts[0])
            distance = int(parts[1])

            if not 0 <= angle <= 180:
                continue

            current_angle = angle
            current_distance = distance

            # 400 means no echo / out of range
            if 0 <= distance <= MAX_DISTANCE:
                points[angle] = distance
            else:
                points.pop(angle, None)

            info.config(
                text=f"ANGLE: {angle}°    "
                     f"DISTANCE: "
                     f"{distance if distance < 400 else 'No echo'}"
                     f"{' cm' if distance < 400 else ''}"
            )

            if distance < 20:
                message = "OBJECT VERY CLOSE"
                colour = "#ff514d"
            elif distance <= MAX_DISTANCE:
                message = "OBJECT DETECTED"
                colour = "#55ffbb"
            else:
                message = "NO OBJECT IN RANGE"
                colour = "#dddddd"

            status.config(text=message, fg=colour)

    except (ValueError, serial.SerialException):
        pass

    draw_radar()
    root.after(30, read_serial)


def close_app():
    try:
        ser.close()
    finally:
        root.destroy()


root.protocol("WM_DELETE_WINDOW", close_app)
draw_radar()
read_serial()
root.mainloop()

