# Automatic Sensor Light

A simple sensor-controlled lamp. The digital sensor output is read on D8 and switches the onboard/external LED on D13.

## Hardware
- Arduino Uno
- Digital-output light/obstacle sensor module (confirm the exact module)
- LED on D13 (or the Uno onboard LED)

## Wiring
| Module | Arduino |
|---|---|
| VCC | 5V (if module is 5V-compatible) |
| GND | GND |
| OUT | D8 |
| Indicator LED | D13 |

```mermaid
flowchart LR
  S[Digital sensor] -->|OUT to D8| A[Arduino Uno]
  A -->|D13| L[LED / indicator]
```

## Important configuration
The original sketch assumes sensor output HIGH means turn the lamp on. Some modules are active-LOW; if your sensor behaves oppositely, invert the condition in the sketch.

## Upload
Open `automatic_light.ino`, select your board/port and upload. Test the sensor output before connecting a higher-current lamp. Use a suitable transistor/relay driver for loads; never drive mains equipment directly from an Arduino pin.