# Hardware Wiring & Test Plan — Fingerprint Attendance Terminal

## Architecture

```mermaid
flowchart LR
  FP["UART fingerprint sensor"] <-->|"Hardware UART: RX0 / TX0"| UNO["Arduino Uno"]
  UNO <-->|"D2–D7"| LCD["16×2 LCD"]
  BTN["Four buttons"] -->|"D8–D11"| UNO
  UNO <-->|"Internal EEPROM"| E["ID reservation data"]
```

## Pin connections

| Component | Arduino Uno |
|---|---|
| LCD RS, E, D4, D5, D6, D7 | D7, D6, D5, D4, D3, D2 |
| Button 1 / 2 / 3 / 4 | D8 / D9 / D10 / D11 |
| Fingerprint sensor TX → Uno RX | D0 (RX) |
| Uno TX → sensor RX | D1 (TX), level-shift if sensor RX is not 5 V tolerant |
| Sensor VCC / GND | Per sensor datasheet / common GND |

The sketch uses the Uno hardware UART for the fingerprint module. Disconnect the sensor's TX line from D0 while uploading if it interferes with bootloader communication. The LCD and buttons use separate pins.

## Bring-up checklist
- [ ] Wire the LCD only and verify the contrast potentiometer is adjusted.
- [ ] Verify each button pulls its input to GND when pressed; the code uses INPUT_PULLUP.
- [ ] Check the fingerprint sensor's exact supply voltage and UART logic levels.
- [ ] Disconnect the sensor from D0/D1, upload the sketch, then reconnect it.
- [ ] Start the board and confirm the LCD reports a sensor error if the module is absent.
- [ ] Connect the sensor and verify initialization at the configured 57600 baud.
- [ ] Enroll one test fingerprint and confirm a template ID is stored.
- [ ] Scan the same finger and confirm a match.
- [ ] Scan a different finger and confirm no match.
- [ ] Test delete menu and verify the selected template is removed.
- [ ] Power-cycle and check whether the sensor templates and EEPROM ID bookkeeping remain consistent.

## Important note
The sketch's attendance functionality is a local enrollment/identification demo. It does not store timestamped attendance records. Fingerprint template storage is generally inside the sensor; the Uno EEPROM only tracks IDs in this sketch.
