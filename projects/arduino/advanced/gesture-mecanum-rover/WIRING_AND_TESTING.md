# Hardware Wiring & Test Plan — ESP32 Gesture-Controlled Mecanum Rover

## Architecture

Two independent ESP32 boards communicate using ESP-NOW. The transmitter reads the MPU6050; the receiver drives four motor channels through a four-channel H-bridge.

```mermaid
flowchart LR
  subgraph TX["Transmitter ESP32"]
    MPU["MPU6050 IMU"]
    T["ESP32 — Wi-Fi / ESP-NOW"]
    MPU <-->|"I2C: SDA 21, SCL 22"| T
  end
  T -. "2.4 GHz ESP-NOW" .-> R
  subgraph RX["Receiver ESP32"]
    R["ESP32 — ESP-NOW"]
    D["4-channel motor driver"]
    R -->|"IN + PWM signals"| D
    D --> M["Four mecanum motors"]
    B["Motor battery"] --> D
    USB["Regulated USB / 5 V supply"] --> R
  end
```

## Transmitter wiring

| MPU6050 | Transmitter ESP32 |
|---|---|
| VCC | 3V3 (use a breakout board confirmed for 3.3 V) |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| INT | Not used by this sketch |

## Receiver motor-driver signal map

| Motor channel | IN1 | IN2 | EN/PWM |
|---|---:|---:|---:|
| Rear right | GPIO 16 | GPIO 17 | GPIO 22 |
| Rear left | GPIO 18 | GPIO 19 | GPIO 23 |
| Front right | GPIO 26 | GPIO 27 | GPIO 14 |
| Front left | GPIO 33 | GPIO 25 | GPIO 32 |

Connect each motor to its driver's corresponding output pair. The motor-driver model is not specified by the supplied source, so check its truth table, enable-pin requirements, current rating and 3.3 V logic compatibility before wiring.

## Power and layout
- Power the receiver ESP32 from a stable regulated supply. Power motors from a separate motor battery through the driver.
- Join ESP32 GND, driver logic GND and motor-supply negative at a common reference.
- Never connect a motor directly to an ESP32 GPIO or 3V3 pin.
- Do not power the motors through the ESP32 board or USB port.
- Add suitable bulk capacitance near the motor driver according to its datasheet.

## Bring-up checklist
- [ ] With motors disconnected, flash the receiver and confirm ESP32 starts without boot-looping.
- [ ] Confirm all four driver channels remain disabled/stopped at startup.
- [ ] Flash the transmitter after replacing the all-zero peer MAC with the receiver's station MAC.
- [ ] Confirm MPU6050 initializes and reports plausible movement values.
- [ ] Confirm ESP-NOW peer registration and packet reception.
- [ ] Test each motor channel individually with the chassis raised.
- [ ] Verify wheel direction and correct motor-to-wheel mapping.
- [ ] Test forward, reverse, lateral, diagonal, rotation and neutral gestures at low speed.
- [ ] Turn off the transmitter and confirm receiver stops the motors after the signal timeout.

## Troubleshooting
- No ESP-NOW packets: verify both boards use the same Wi-Fi channel, peer MAC, antenna range and compatible ESP32 Arduino core.
- Compile errors around `ledcSetup` / `ledcAttachPin`: this receiver uses the legacy LEDC API; use the documented ESP32 core version in the project README or port the PWM setup to the installed core API.
- MPU6050 not detected: check SDA/SCL, 3.3 V supply and I2C address.
- One wheel runs backwards: swap that motor's output wires or invert that channel's direction logic.

**Before testing:** the current receiver source uses ESP32 GPIO 22 as a motor PWM output. That is separate from the transmitter's I2C GPIO 22 because the boards are different. Confirm the actual motor-driver wiring against the table.
