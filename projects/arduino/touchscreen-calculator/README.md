# TFT Touchscreen Calculator

A four-function calculator for a 2.4-inch MCUFRIEND resistive touchscreen shield. Includes addition, subtraction, multiplication, division, percentage, sign toggle, decimal input, delete and clear.

## Hardware and libraries
- Arduino Uno
- 2.4-inch MCUFRIEND-compatible 240×320 resistive TFT shield (reported controller ID 0x9341)
- Arduino IDE libraries: `MCUFRIEND_kbv`, `Adafruit GFX Library`, `Adafruit TouchScreen`

## Display and touch configuration
The sketch uses portrait orientation and four-corner touch calibration values recorded for the author's shield:
- X: 194–853
- Y: 346–930

Touch panels vary. If touches select the wrong buttons, run a touch calibration sketch and update `TS_MINX`, `TS_MAXX`, `TS_MINY`, and `TS_MAXY`.

```mermaid
flowchart TD
 U[Arduino Uno] --> T[TFT display]
 T -->|Resistive touch coordinates| C[TouchScreen library]
 C --> K[Calculator keypad logic]
 K --> T
```

## Upload
Install all three libraries from Library Manager, open `touchscreen_calculator.ino`, select Arduino Uno and upload. The sketch prints touch coordinates and startup information to Serial at 9600 baud.

## Features and scope
- Standard two-operand operations and chained operation entry
- Decimal, percentage, sign change, DEL and AC
- Division-by-zero error display
- Floating-point formatting to eight decimal places

This is an educational calculator, not a scientific calculator. Validate touch calibration and display controller ID on your specific shield.