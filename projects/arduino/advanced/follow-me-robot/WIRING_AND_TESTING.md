# Hardware Wiring & Test Plan — Follow-Me Robot

## Architecture

```mermaid
flowchart LR
  IR["Left / right IR sensors"] -->|"A0 / A3"| UNO["Arduino Uno"]
  SONAR["HC-SR04"] <-->|"TRIG A2 / ECHO A1"| UNO
  UNO -->|"D10"| SERVO["Servo scan mount"]
  UNO --> SHIELD["Adafruit Motor Shield V1"]
  SHIELD --> MOTORS["Four DC motors"]
  BAT["Motor battery"] --> SHIELD
```

## Pin connections

| Component | Arduino Uno |
|---|---:|
| Left IR sensor output | A0 |
| Right IR sensor output | A3 |
| HC-SR04 TRIG / ECHO | A2 / A1 |
| Servo signal | D10 (Motor Shield V1 servo header) |
| Four motors | Motor Shield ports M1–M4 |
| HC-SR04 VCC / GND | 5V / GND, if module supports 5 V |

The sketch uses the Adafruit Motor Shield V1 `AFMotor` library. It is not directly compatible with the newer Motor Shield V2 library. Check the exact shield revision before wiring.

## Power notes
- Use the motor shield's separate motor supply input with a battery suitable for the motors.
- Keep the Arduino logic supply and motor supply within the shield's documented arrangement; share grounds as required by the shield.
- Do not power four motors from the Uno 5 V regulator.
- Ensure the servo does not mechanically bind during its initial sweep.

## Bring-up checklist
- [ ] Confirm shield version and install the matching AFMotor library.
- [ ] Test HC-SR04 distance readings with wheels disconnected.
- [ ] Confirm no-echo readings are handled as zero/unknown and cause a stop.
- [ ] Test each IR sensor and record its idle/obstacle polarity.
- [ ] Test the servo sweep with the linkage disconnected.
- [ ] Raise the chassis so wheels cannot touch the floor.
- [ ] Test each motor port independently at low speed.
- [ ] Verify forward and reverse direction for all four motors.
- [ ] Test obstacle detection and stop behaviour.
- [ ] Test follow behaviour in a clear area at low speed.

## Source note
The sketch includes a finite ultrasonic pulse timeout. Confirm the actual source file compiles before uploading; if your local copy contains literal backslash-n text or compiler errors, use the corrected repository version and re-check it with the Arduino IDE.
