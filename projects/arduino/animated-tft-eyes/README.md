# Animated TFT Eyes

An animated face for a 2.4-inch MCUFRIEND-style parallel TFT. The eyes look in several directions, blink, greet the user and then enter an idle animation.

## Hardware and libraries
- Arduino Uno
- 2.4-inch MCUFRIEND-compatible TFT shield (reported controller ID: 0x9341)
- Arduino IDE libraries: `MCUFRIEND_kbv` and `Adafruit GFX Library`

## Wiring / shield note
The TFT shield occupies many Uno pins (commonly D2–D9 and A0–A4). Stack the shield directly on the Uno and do not attach other modules to pins used by the shield.

```mermaid
flowchart LR
  U[Arduino Uno] --> T[MCUFRIEND TFT]
  U --> A[Eye animation state machine]
  A --> T
  A --> B[Look / blink / greeting / idle]
```

## Upload
Install both libraries through Arduino IDE Library Manager. Open `animated_tft_eyes.ino`, select Arduino Uno and upload. The sketch assumes a landscape 320×240 display and falls back to controller ID 0x9341 for common unreadable IDs.

**Hardware verification:** Display shield variants differ. Confirm the controller ID and orientation on your exact shield if the screen is blank or rotated.