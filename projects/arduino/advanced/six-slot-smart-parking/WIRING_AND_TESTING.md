# Hardware Wiring & Test Plan — Six-Slot Smart Parking

## Architecture

```mermaid
flowchart LR
  S["Six slot sensors"] -->|"D5–D10"| UNO["Arduino Uno"]
  E["Entry sensor D2"] --> UNO
  X["Exit sensor D4"] --> UNO
  UNO -->|"D3"| SERVO["Gate servo"]
  UNO <-->|"A0–A5 used as digital I/O"| LCD["20×4 LCD"]
```

## Pin connections

| Component | Arduino Uno |
|---|---:|
| Entry sensor output | D2 |
| Exit sensor output | D4 |
| Slot sensors 1–6 outputs | D5, D6, D7, D8, D9, D10 |
| Servo signal | D3 |
| LCD RS, E, D4, D5, D6, D7 | A4, A5, A3, A2, A1, A0 |
| Sensor supply / common ground | According to sensor module; GND common |

The sketch assumes active-LOW sensors and configures them with INPUT_PULLUP. The LCD uses analog-labelled Uno pins as digital pins; that is valid on an Uno. The I2C pins A4/A5 are therefore occupied by the LCD in this build.

## Power notes
- Power the servo from a separate regulated supply sized for its stall current.
- Join servo-supply GND to Arduino GND.
- Confirm each IR module output is compatible with 5 V Uno inputs.
- Do not connect a real vehicle barrier; this is a tabletop model only.

## Bring-up checklist
- [ ] Test LCD contrast and verify all four rows.
- [ ] Test each sensor individually; confirm an unblocked sensor reads HIGH and a blocked sensor reads LOW.
- [ ] If sensor polarity differs, adapt the code before testing the gate.
- [ ] Test the servo at 90° and 180° with the gate arm disconnected.
- [ ] Attach a lightweight model arm and confirm it moves freely.
- [ ] Occupy one bay at a time and verify the free count changes correctly.
- [ ] Trigger entry with available spaces and confirm the gate opens.
- [ ] Simulate all six occupied spaces and verify entry is rejected.
- [ ] Trigger exit and confirm the gate opens.
- [ ] Confirm gate closes after the configured interval.

## Limitation
This sketch opens a gate based on sensor events and slot availability. It is not a safety-rated barrier controller and has no anti-crush protection.
