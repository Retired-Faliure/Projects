# Bidirectional Visitor Counter

A doorway counter using two sequential IR sensors and a single-digit seven-segment display. Sensor A followed by B counts an entry; B followed by A counts an exit.

## Pin map
| Component | Arduino pins |
|---|---|
| Sensor A / Sensor B | D12 / D13 |
| Seven-segment a,b,c,d,e,f,g | D4,D5,D7,D8,D9,D11,D10 |

Use a **common-cathode** display with one 220–330 Ω resistor per segment. Sensors are assumed active-LOW and use INPUT_PULLUP.

## Behaviour
A small state machine recognizes the order of sensor activation and expires incomplete sequences after 1.5 seconds. The displayed count is bounded from 0 to 9; serial output reports ENTRY/EXIT events.

## Limitations
A single-digit display caps the count at nine. Closely spaced people, tailgating, or simultaneous sensor activation can cause missed counts. For a real doorway, use a wider sensor beam and validate the algorithm.

## Verification
Source reviewed. Confirm display type, segment order, and sensor output polarity before powering the circuit.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
