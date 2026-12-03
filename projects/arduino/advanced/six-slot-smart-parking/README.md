# Six-Slot Smart Parking Demonstrator

An Arduino Uno parking-lot model that reads six bay sensors, reports occupancy on a 20×4 LCD, and opens a small servo barrier when an entry or exit sensor is triggered.

## Pin map
| Component | Arduino pins |
|---|---|
| Entry / exit sensors | D2 / D4 |
| Six bay sensors | D5–D10 |
| Gate servo signal | D3 |
| LCD RS, E, D4–D7 | A4, A5, A3, A2, A1, A0 |

The sketch assumes active-LOW sensors. Change the logic if your modules use active-HIGH outputs.

## Hardware
Arduino Uno, six IR slot sensors, two gate sensors, 20×4 parallel LCD, SG90-class servo, external regulated servo supply, and a model barrier.

## Behaviour
The free-slot count is derived from the six bay sensors on every loop rather than maintained as a separate counter. Entry is denied when all six bays are occupied. The gate closes after a configurable interval.

## Safety
This is a tabletop demonstrator, not a certified vehicle barrier. Do not connect it to a real parking gate. Power the servo from a suitable supply and share ground with the Arduino.

## Verification
Source reviewed. Sensor polarity, gate timing, and servo travel must be tested with the actual model.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
