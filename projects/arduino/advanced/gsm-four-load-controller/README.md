# GSM Four-Load Controller

A SIM800L/SIM900-style SMS controller for four low-voltage relay channels. Authorized phone numbers can send commands to switch individual channels, switch all channels, or request status. Relay state is stored in EEPROM.

## Pin map
| Component | Arduino pins |
|---|---|
| GSM module RX/TX | D8 / D9 (SoftwareSerial) |
| Relay channels 1–4 | D2, D3, D4, D5 |

The source assumes an active-LOW relay board (LOW = energized). Verify your relay module before connecting a load.

## Configuration
Before uploading, replace `SET_AUTHORIZED_NUMBER_1` and `SET_AUTHORIZED_NUMBER_2` with the intended full phone numbers including country code. The supplied personal phone number has been removed.

SMS commands: `load1on`, `load1off`, ... `load4on`, `load4off`, `allon`, `alloff`, and `loadstatus`.

## Power and safety
SIM800L modules can draw high current bursts and usually require a dedicated supply within the module's specified voltage range. Do not power the modem from the Uno 5 V pin. This is a low-voltage learning project; mains wiring requires properly rated, enclosed, isolated hardware and a qualified person.

## Verification
Source reviewed and the original hard-coded phone number removed. GSM network registration, SMS parsing, EEPROM behaviour, and relay polarity require hardware testing.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
