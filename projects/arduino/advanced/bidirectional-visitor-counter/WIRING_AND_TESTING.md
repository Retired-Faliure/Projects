# Hardware Wiring & Test Plan — Bidirectional Visitor Counter

## Architecture

```mermaid
flowchart LR
  A["IR sensor A — D12"] --> UNO["Arduino Uno"]
  B["IR sensor B — D13"] --> UNO
  UNO -->|"D4, D5, D7–D11"| SEG["Common-cathode 7-segment display"]
```

## Pin connections

| Display segment | Arduino Uno |
|---|---:|
| a | D4 |
| b | D5 |
| c | D7 |
| d | D8 |
| e | D9 |
| f | D11 |
| g | D10 |

| Other connection | Arduino Uno |
|---|---:|
| Sensor A output | D12 |
| Sensor B output | D13 |
| Sensor VCC / GND | As specified by module; common GND |

The code expects active-LOW sensors and uses INPUT_PULLUP. The display must be common-cathode for the current segment logic. Add a separate 220–330 Ω resistor in series with every segment line. Connect the common cathode pin(s) to GND.

## Bring-up checklist
- [ ] Confirm display type is common-cathode before connecting it.
- [ ] Identify segment pins from the display datasheet; physical pin order varies by model.
- [ ] Wire each segment through its own resistor.
- [ ] Upload and verify the display shows zero.
- [ ] Test each sensor's active and idle logic in Serial Monitor or with a simple pin test.
- [ ] Move an object across A then B and verify count increments.
- [ ] Move an object across B then A and verify count decrements.
- [ ] Verify count never goes below zero or above nine.
- [ ] Test incomplete sequences and confirm they expire after 1.5 seconds.
- [ ] Test slow and fast crossings; record missed or double counts.

## Limitations
The display is single digit (0–9). Two sensors can miscount people walking side-by-side or tailgating. The sensor spacing and timeout need calibration for the doorway geometry.
