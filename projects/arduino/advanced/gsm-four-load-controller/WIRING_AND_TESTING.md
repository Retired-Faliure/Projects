# Hardware Wiring & Test Plan — GSM Four-Load Controller

## Architecture

```mermaid
flowchart LR
  SIM["SIM card + GSM module"] <-->|"D8 / D9 SoftwareSerial"| UNO["Arduino Uno"]
  UNO <-->|"EEPROM"| E["Saved relay states"]
  UNO -->|"D2–D5"| RELAY["Four-channel relay board"]
  RELAY --> LOAD["Low-voltage test loads"]
```

## Pin connections

| Component | Arduino Uno |
|---|---:|
| GSM module TX → Arduino RX | D8 |
| Arduino TX D9 → GSM module RX | D9 through level shifting as required |
| Relay channels 1–4 | D2, D3, D4, D5 |
| GSM / relay grounds | Common GND, according to module design |

The source assumes active-LOW relay inputs: LOW = relay energized/load ON, HIGH = OFF. Verify this on your relay board before attaching any load.

## Power notes
- SIM800L-class modules can require high current bursts and a tightly regulated supply at the module's specified voltage. Do not power a bare SIM800L directly from the Uno 5 V pin.
- Some GSM breakout boards include regulators; check the exact board's input-voltage range.
- Use a separate supply for the relay coils if required by the board.
- Do not connect mains voltage for testing. Use low-voltage DC lamps or LEDs with suitable current limiting.
- Keep all wiring enclosed and insulated; relay contacts can expose hazardous voltage in other applications.

## Configuration
Before testing SMS control, replace `SET_AUTHORIZED_NUMBER_1` and `SET_AUTHORIZED_NUMBER_2` in the sketch with test numbers you control, including country code. Keep these values private.

## Bring-up checklist
- [ ] Test the Uno and relay board separately with no load connected.
- [ ] Confirm all relays default to OFF after reset and power loss.
- [ ] Power the GSM module from a suitable regulated supply.
- [ ] Confirm SIM is active, PIN is handled, antenna is fitted and network registration succeeds.
- [ ] Open Serial Monitor at 9600 baud and inspect AT-command initialization.
- [ ] Send a test SMS from an authorized number and verify only the intended relay changes.
- [ ] Send a command from an unauthorized number and verify no relay changes.
- [ ] Test `loadstatus`, `allon` and `alloff`.
- [ ] Power-cycle and verify EEPROM-restored states are correct and safe.
- [ ] Attach low-voltage test loads only after relay logic has been verified.

## Commands
`load1on`, `load1off` through `load4on`, `load4off`, plus `allon`, `alloff` and `loadstatus`.

## Limitation
This is an educational SMS relay controller. SMS delivery is not guaranteed and should not be treated as a safety-critical or security-grade control channel.
