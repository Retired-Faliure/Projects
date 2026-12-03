# Ultrasonic Radar

A desktop radar-style visualization using an Arduino Uno, HC-SR04 ultrasonic sensor and servo. The Arduino sweeps the sensor through 0–180° and streams `angle,distance` CSV lines. The Python Tkinter app plots detected objects on a semicircular radar.

## Hardware
- Arduino Uno
- HC-SR04 ultrasonic sensor
- SG90-compatible servo
- External regulated 5V supply for the servo (recommended)
- PC and USB cable

## Pin map
| Device | Uno pin |
|---|---|
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| Servo signal | D11 |
| Serial | USB D0/D1 |

Power the HC-SR04 from 5V/GND. Power the servo from a suitable regulated 5V supply and connect its GND to Arduino GND. Do not power a loaded servo from the Uno 5V pin.

```mermaid
flowchart LR
 U[Arduino Uno] --> S[Servo sweeps sensor]
 H[HC-SR04] -->|Echo distance| U
 U -->|angle,distance CSV at 115200| P[Python Tkinter radar]
 P --> R[Semicircular radar display]
```

## Python setup
```powershell
py -m pip install -r requirements.txt
```
Set `PORT` in `sonar_radar.py` to the COM port shown in Device Manager. Close Serial Monitor, upload `ultrasonic_radar.ino`, then run:
```powershell
py sonar_radar.py
```

## Serial protocol
One line per scan point: `<angle>,<distance_cm>`. A distance of `400` represents no echo/out of range. Both sides use 115200 baud.

**Adaptation:** The original uploaded Arduino sketch controlled a proximity-operated lid and emitted a different serial format. It has been replaced with a servo-sweep firmware matching the desktop radar application.