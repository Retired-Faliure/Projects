# Arduino + Laptop Voice Assistant

A sensor-aware Arduino assistant with an animated TFT face and laptop speech output. The Uno reads an IR obstacle sensor and HC-SR04 ultrasonic sensor, optionally reads an LDR, and sends event labels to a Windows Python companion over USB serial. Windows System.Speech speaks the events. This is rule-based automation, not a conversational AI model.

## Hardware
Arduino Uno · MCUFRIEND 2.4-inch TFT shield (reported ID 0x9341) · HC-SR04 · digital IR obstacle module · SG90-compatible servo · optional LDR · Windows laptop.

## Pin map
| Device | Uno pin |
|---|---|
| TFT shield | Common shield uses D2–D9 and A0–A4 |
| Servo signal | D10 |
| HC-SR04 TRIG / ECHO | D11 / D12 |
| IR module OUT | D13 |
| Optional LDR analog output | A5 |
| USB serial | D0/D1 reserved |

## Wiring overview
```mermaid
flowchart TD
 U[Arduino Uno] --> TFT[2.4 inch TFT]
 H[HC-SR04] -->|TRIG D11 / ECHO D12| U
 IR[IR obstacle sensor] -->|OUT D13| U
 S[Servo] -->|Signal D10| U
 L[Optional LDR] -->|A5| U
 U <-->|USB serial events| P[Windows Python companion]
 P --> V[Windows speech / Bluetooth speaker]
```

- Servo: power from a regulated external 5V supply; join supply GND to Uno GND. Do not connect external +5V to Uno 5V.
- HC-SR04: VCC→5V, GND→GND, TRIG→D11, ECHO→D12.
- IR: VCC→5V, GND→GND, OUT→D13. Firmware assumes active-LOW; adjust `IR_ACTIVE_LOW` if required.
- Optional bare LDR: 5V→LDR→A5, 10kΩ resistor from A5→GND. Keep `USE_LDR 0` until wired/calibrated.
- Keep D0/D1 free for USB serial. Touch/microSD functions are not used.

## Libraries and setup
Install `MCUFRIEND_kbv` and `Adafruit GFX Library` from Arduino IDE Library Manager. `Servo` is included with the AVR core.

On Windows:
```powershell
py -m pip install -r requirements.txt
```
Set `PORT = "COM5"` in `laptop_assistant.py` to the COM port shown in Device Manager. Upload `arduino_assistant.ino`, close Serial Monitor, then run:
```powershell
py laptop_assistant.py
```
Pair a Bluetooth speaker and select it as the Windows default output if desired.

## Event protocol
Arduino emits `EVT:BOOT`, `EVT:IR`, `EVT:NEAR`, `EVT:DARK`, or `EVT:IDLE`; Python maps these to speech.

## Calibration and limitations
Tune proximity thresholds and optional LDR thresholds for your installation. The laptop must remain on and run the Python companion. This is not a certified safety/security alarm; MQ-6 is not connected in this version. Physically verify each sensor, display and servo on your hardware.