# RFID Access-Control Demonstrator

A serial-output RFID reader demo that checks a scanned 12-character UID against a locally configured allowlist, reports the result on a 20×4 LCD, drives status LEDs/buzzer, and briefly energizes a relay.

## Pin map
| Component | Arduino pins |
|---|---|
| LCD RS, E, D4–D7 | D13, D12, D11, D10, D9, D8 |
| Red LED / green LED / buzzer | D5 / D6 / D7 |
| Relay input | D4 |
| RFID reader serial output | Hardware Serial RX (D0) |

The reader must emit a 12-character UID at 9600 baud. Disconnect its TX wire from D0 while uploading. The sketch uses the Uno hardware serial port for the reader.

## Configure
Edit `AUTHORIZED_UIDS` in `rfid_access_control.ino` and replace the sample values with your own card UIDs. The supplied personal card IDs and names have not been copied into this public version.

## Relay behaviour
The example assumes an active-LOW relay: LOW unlocks and HIGH locks. Verify the relay board's logic with no load connected before use.

## Safety and limitations
This is a classroom demonstrator, not a certified lock. A plain UID allowlist can be cloned on some RFID technologies and should not protect valuable property. Use only a low-voltage test load; real door hardware needs a properly engineered, fail-safe design.

## Verification
Source reviewed and personal UID/name data removed. Reader protocol, relay polarity, and hardware behaviour still require bench testing.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
