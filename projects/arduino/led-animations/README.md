# LED Animation Lab

A three-LED Arduino experiment combining six visual patterns: breathing fade, travelling brightness wave, SOS Morse code, 3-bit binary counter, Knight Rider sweep, and a traffic-style countdown.

## Hardware
- Arduino Uno or compatible board
- Red LED on D11, yellow LED on D9, green LED on D10
- One current-limiting resistor (220–330 Ω) per LED
- Breadboard and jumper wires

## Wiring
| LED | Arduino pin |
|---|---:|
| Red | D11 (PWM) |
| Yellow | D9 (PWM) |
| Green | D10 (PWM) |

Connect each LED anode through its own resistor to the assigned pin; connect each cathode to GND.

## Block diagram
```mermaid
flowchart LR
  A[Arduino Uno] --> B[D11 Red LED]
  A --> C[D9 Yellow LED]
  A --> D[D10 Green LED]
  A --> E[Six timed animation routines]
```

## Upload
Open `led_animations.ino` in Arduino IDE, select the correct board and port, then upload. The patterns run continuously in sequence.

**Notes:** PWM pins are required for smooth fades. Do not connect LEDs directly without current-limiting resistors.