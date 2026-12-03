# Traffic Light Sequence

A basic three-LED traffic signal simulation using timed green, yellow and red phases.

## Hardware
- Arduino Uno
- Red LED: D11
- Yellow LED: D12
- Green LED: D13
- Three 220–330 Ω resistors

## Wiring
Connect each LED anode through its own resistor to its assigned pin; connect cathodes to GND.

```mermaid
flowchart TD
  A[Arduino Uno] --> R[D11 Red]
  A --> Y[D12 Yellow]
  A --> G[D13 Green]
  G -->|5 seconds| Y
  Y -->|2 seconds| R
  R -->|5 seconds| G
```

## Timing
Green: 5 s · Yellow: 2 s · Red: 5 s. The sequence repeats continuously.

## Upload
Open `traffic_light.ino` in Arduino IDE and upload to an Uno-compatible board. This is a learning/demo circuit, not a road traffic controller.