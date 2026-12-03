# ESP32 Gesture-Controlled Mecanum Rover

A two-board ESP32 rover controlled by hand tilt. The transmitter reads an MPU6050 and sends compact axis values over ESP-NOW; the receiver maps those values to four mecanum-wheel motor outputs.

## Hardware
- 2 × ESP32 development boards
- MPU6050 IMU on the transmitter
- 4 × DC gear motors and a compatible 4-channel H-bridge
- Battery sized for the motors, wiring, and chassis

## Files
- `transmitter/transmitter.ino` — MPU6050 DMP + ESP-NOW sender
- `receiver/receiver.ino` — ESP-NOW receiver + four motor channels

## Setup
1. Install the ESP32 Arduino core **2.0.17** (the receiver uses the legacy LEDC API).
2. Install the I2Cdevlib MPU6050 dependencies used by the transmitter.
3. Flash the receiver and read its station MAC address with `WiFi.macAddress()`.
4. Replace the all-zero `receiverMacAddress` in the transmitter with that address.
5. Match the motor driver wiring to the pin map in `motorPins` in the receiver source.
6. Flash the transmitter, calibrate the MPU6050 on a level surface, and test with the wheels lifted.

## Safety and limitations
- The all-zero receiver MAC is a placeholder; the transmitter will not connect until it is replaced.
- The original motor pin map is retained; verify it against your own driver before connecting motors.
- Use a separate motor supply with a common ground. Do not power motors from the ESP32 3.3 V pin.
- Test movement commands with the chassis raised before floor testing.

## Verification
Source reviewed and documented. No ESP32 compilation or physical rover test has been performed in this session.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
