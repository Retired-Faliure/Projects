# Dual-Axis Solar Tracker with INA219

A light-seeking panel mount using four LDRs and two servos. An INA219 current sensor reports panel current on a 16×2 LCD and over Serial.

## Hardware
- Arduino Uno
- 4 × LDRs with voltage-divider resistors
- 2 × servos and a mechanically suitable mount
- INA219 current sensor
- 16×2 LCD

## Pin map
| Component | Arduino pins |
|---|---|
| Top-left / top-right LDR | A3 / A2 |
| Bottom-left / bottom-right LDR | A0 / A1 |
| Horizontal / vertical servo | D9 / D10 |
| LCD RS, E, D4–D7 | D2, D3, D4, D5, D6, D7 |
| INA219 | I2C: A4 (SDA), A5 (SCL) |

## Setup
Install Adafruit INA219 and use the standard Servo and LiquidCrystal libraries. Mount the LDRs with a cross-shaped divider so each sensor sees a different quadrant. Adjust the tolerance and servo limits for your mechanics.

## Measurement note
The supplied sketch measures current with INA219. The original voltage-divider implementation was commented out and conflicted with the Uno's I2C pins, so this version reports current and servo positions only; it does not display panel voltage or calculate power.

## Verification
Source reviewed. Servo direction, LDR polarity, INA219 wiring, and mechanical travel require bench testing.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
