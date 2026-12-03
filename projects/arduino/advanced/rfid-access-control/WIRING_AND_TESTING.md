# Hardware Wiring & Test Plan — RFID Access-Control Demonstrator

## Architecture

```mermaid
flowchart LR
  TAG["RFID tag"] --> READER["Serial-output RFID reader"]
  READER -->|"UID text at 9600 baud"| UNO["Arduino Uno"]
  UNO <-->|"D8–D13"| LCD["20×4 LCD"]
  UNO --> LED["Red / green LEDs"]
  UNO --> BUZ["Buzzer"]
  UNO --> RELAY["Relay module"]
```

## Pin connections

| Component | Arduino Uno |
|---|---:|
| LCD RS, E, D4, D5, D6, D7 | D13, D12, D11, D10, D9, D8 |
| Red LED | D5 through its own resistor |
| Green LED | D6 through its own resistor |
| Buzzer control | D7 (use a transistor driver if buzzer current exceeds GPIO rating) |
| Relay IN | D4 |
| RFID reader TX | D0 (hardware Serial RX) |
| RFID reader RX | Not used by this sketch |

This sketch expects a reader that sends a 12-character UID string over UART at 9600 baud. It is not a generic wiring diagram for RC522 SPI modules. Check the exact reader protocol before connecting it.

## Power and safety
- Confirm reader supply and UART logic levels from its datasheet.
- Disconnect the reader's TX wire from D0 during sketch upload if needed.
- The code assumes an active-LOW relay: LOW energizes it, HIGH de-energizes it. Test the relay with no load first.
- Use a low-voltage test lamp or LED load only. Do not connect a door lock or mains appliance as a first test.
- The sample UID list intentionally contains placeholders; add only test UIDs you are authorized to use.

## Bring-up checklist
- [ ] Verify LCD contrast, backlight and all four rows.
- [ ] Test red and green LEDs separately with current-limiting resistors.
- [ ] Test buzzer using the correct driver circuit.
- [ ] Test relay polarity with no load attached and confirm default state is locked/off.
- [ ] Confirm RFID reader sends exactly 12 UID characters at 9600 baud.
- [ ] Upload code with reader TX disconnected from D0 if required.
- [ ] Add a test UID to the allowlist and verify access is granted.
- [ ] Scan a different UID and verify access is denied.
- [ ] Confirm relay returns to locked state after the configured five seconds.
- [ ] Power-cycle and verify the relay starts in the locked/off state.

## Limitation
A UID allowlist is not strong authentication: some RFID tags can be cloned. This is an educational demo, not a certified access-control system.
