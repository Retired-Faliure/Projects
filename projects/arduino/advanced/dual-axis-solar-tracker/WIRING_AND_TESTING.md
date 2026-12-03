# Hardware Wiring & Test Plan — Dual-Axis Solar Tracker

## Architecture

```mermaid
flowchart LR
  LDR["Four LDR dividers"] -->|"A0–A3"| UNO["Arduino Uno"]
  UNO -->|"D9 / D10"| SV["Horizontal / vertical servos"]
  INA["INA219 current sensor"] <-->|"I2C A4 / A5"| UNO
  UNO <-->|"D2–D7"| LCD["16×2 LCD"]
  PANEL["Low-voltage test panel / source"] --> INA
```

## Pin connections

| Component | Arduino Uno |
|---|---|
| Top-left / top-right LDR divider outputs | A3 / A2 |
| Bottom-left / bottom-right LDR divider outputs | A0 / A1 |
| Horizontal / vertical servo signal | D9 / D10 |
| INA219 SDA / SCL | A4 / A5 |
| LCD RS, E, D4, D5, D6, D7 | D2, D3, D4, D5, D6, D7 |
| Common ground | GND |

Each LDR needs a voltage divider. The source code assumes four analog voltage readings; mount the LDRs with a cross-shaped shade so each sees a different quadrant.

## Power notes
- Power servos from a separate regulated supply sized for their stall current. Join its ground to Arduino GND.
- Do not power two servos from the Uno 5 V pin.
- Check the INA219 breakout's voltage range and connect it in series with the low-voltage panel supply as specified by its board documentation.
- Do not route panel current through the Arduino board.
- Keep the solar-panel test setup low-voltage and current-limited.

## Bring-up checklist
- [ ] Test each LDR divider with a multimeter and Serial readings.
- [ ] Shade each quadrant separately and confirm the corresponding sensor changes.
- [ ] Test horizontal servo alone at its centre position.
- [ ] Test vertical servo alone at its centre position.
- [ ] Confirm mechanical linkages do not jam at the 5° and 175° limits.
- [ ] Power the servos from their separate supply and verify common ground.
- [ ] Connect INA219 to I2C and confirm the sketch detects it.
- [ ] Verify current reading with a known low-voltage load.
- [ ] Check LCD current and servo-position readouts.
- [ ] Test tracking under a fixed light source before outdoor sunlight.

## Measurement limitation
The published sketch measures current only. It does not currently measure panel voltage or calculate electrical power.
