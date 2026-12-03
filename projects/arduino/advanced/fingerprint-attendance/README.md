# Fingerprint Attendance Terminal

An Arduino-based fingerprint enrollment and identification demo with a 16×2 LCD, four menu buttons, sensor template storage, and EEPROM bookkeeping for available IDs.

## Hardware
- Arduino Uno
- UART fingerprint sensor supported by Adafruit Fingerprint Sensor Library
- 16×2 LCD
- Four push buttons

## Pin map
| Component | Arduino pins |
|---|---|
| LCD RS, E, D4, D5, D6, D7 | 7, 6, 5, 4, 3, 2 |
| Menu buttons | D8, D9, D10, D11 (INPUT_PULLUP) |
| Fingerprint sensor TX/RX | D0/D1 hardware UART |

The fingerprint sensor uses the Uno hardware serial pins. Disconnect it while uploading sketches and do not expect USB Serial Monitor output while the sensor is using the same UART.

## Setup
1. Install the Adafruit Fingerprint Sensor Library.
2. Wire the LCD and buttons as listed above; each button connects its input pin to GND when pressed.
3. Connect the sensor UART at the baud rate supported by the module (the sketch uses 57600).
4. Upload and verify the sensor responds to `verifyPassword()`.
5. Enroll a finger, scan it, and use the delete menu to remove a stored template.

## Notes
The sketch is an attendance-terminal foundation. It identifies sensor template IDs; it does not provide a timestamped attendance database or secure access-control guarantee. EEPROM bookkeeping tracks reserved IDs and can become inconsistent if sensor templates are cleared independently.

## Verification
Source reviewed and the previously disabled sensor-password check has been enabled. No sensor hardware test has been performed.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
