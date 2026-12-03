# Wireless Sign-Language Glove Prototype

A glove-style sensor prototype that reads three flex sensors and two force-sensitive resistors, matches their readings against predefined ranges, and sends a small vocabulary of words over an HC-05/HC-06 Bluetooth serial link.

## Hardware
- Arduino Mega 2560 (A7 is used)
- 3 × flex sensors, 2 × FSRs, suitable voltage-divider resistors
- HC-05/HC-06 Bluetooth serial module
- Glove, breadboard, jumper wires, regulated power

## Pin map
| Signal | Arduino pin |
|---|---:|
| Flex 1 / Flex 2 / Flex 3 | A0 / A1 / A3 |
| FSR 1 / FSR 2 | A5 / A7 |
| Bluetooth RX/TX | D2 / D3 (SoftwareSerial) |

## Setup
1. Install the sketch on an Arduino Mega 2560.
2. Wire each resistive sensor as a voltage divider and connect grounds together.
3. Pair a phone or computer with the Bluetooth module and open a serial terminal.
4. Observe the raw sensor readings, then tune the threshold ranges in the `if` conditions for your glove and hand.
5. Test one gesture at a time and record repeatability before adding new vocabulary.

## Important limitation
This is a fixed-threshold educational prototype for a small set of predefined words. It does **not** translate a complete sign language, grammar, facial expression, or continuous conversation. Sensor thresholds vary by person, glove fit, and sensor batch.

## Verification
Source reviewed. Thresholds require calibration on the actual glove; no physical test has been performed.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
