# Hardware Wiring & Test Plan — Wireless Sensor Glove

## Architecture

Three flex sensors and two force-sensitive resistors form five analog inputs. The Arduino Mega classifies a few example patterns and sends text over a Bluetooth serial module.

```mermaid
flowchart LR
  F["3 flex sensors + 2 FSRs"] --> A["Voltage-divider inputs"]
  A --> M["Arduino Mega 2560"]
  M -->|"D2 / D3 SoftwareSerial"| BT["HC-05 / HC-06"]
  BT -. "Bluetooth serial" .-> P["Phone / PC terminal"]
```

## Pin connections

| Sensor / module | Arduino Mega |
|---|---:|
| Flex sensor 1 divider output | A0 |
| Flex sensor 2 divider output | A1 |
| Flex sensor 3 divider output | A3 |
| FSR 1 divider output | A5 |
| FSR 2 divider output | A7 |
| Bluetooth TXD → Arduino RX | D2 |
| Arduino TX D3 → Bluetooth RXD | D3 through a suitable voltage divider |
| All grounds | GND |

Each flex sensor and FSR needs its own voltage-divider circuit. Start with a resistor in the 10 kΩ range and adjust after measuring the actual sensor's resistance range. The sketch currently treats a reading ABOVE the threshold as active. Check the ADC value in both relaxed and activated states: if bending or pressing makes the value fall, either reverse that sensor's divider orientation or invert the corresponding comparison in the sketch. Flex sensors and FSRs can have different response directions, so verify each one independently. Never connect a bare resistive sensor directly between an analog pin and a supply without a divider.

## Power notes
- Use a regulated supply suitable for the Mega and Bluetooth module.
- Many HC-05 breakout boards accept 5 V on VCC but their RX logic input is not necessarily 5 V tolerant. Check the exact breakout board.
- Share ground between Arduino, sensor dividers and Bluetooth module.
- A7 is available on the Mega 2560; it is not available as an analog input on a standard Uno.

## Bring-up checklist
- [ ] Upload the sketch with Bluetooth module disconnected if it interferes with serial upload.
- [ ] Open Serial Monitor at 9600 baud.
- [ ] Bend each flex sensor separately and confirm only its corresponding reading changes substantially.
- [ ] Press each FSR separately and confirm its reading changes.
- [ ] Record relaxed and activated readings for every sensor.
- [ ] Adjust `FLEX_BEND_THRESHOLD` and `FSR_PRESS_THRESHOLD` from measured values.
- [ ] Pair the Bluetooth module and verify text arrives in a terminal.
- [ ] Test each example gesture repeatedly; check false triggers between gestures.
- [ ] Confirm the glove returns to a neutral pattern when the hand relaxes.

## Important limitation
This is a threshold-pattern demonstration, not a complete sign-language translator. The example thresholds and gesture mappings are placeholders for calibration. It does not model grammar, facial expression or continuous signing.
