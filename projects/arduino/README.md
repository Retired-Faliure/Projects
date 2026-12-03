# Arduino & Embedded Systems Portfolio

A collection of Arduino Uno and ESP32 experiments, from basic sensor/LED exercises to TFT interfaces and PC-connected sensor applications.

## Projects

| Project | Platform | Summary |
|---|---|---|
| [LED Animation Lab](led-animations/) | Arduino Uno | Six LED effects: breathing, wave, SOS, binary counter, Knight Rider and countdown |
| [Automatic Sensor Light](automatic-light/) | Arduino Uno | Digital sensor-controlled indicator/lamp |
| [Traffic Light Sequence](traffic-light/) | Arduino Uno | Timed three-LED signal sequence |
| [Animated TFT Eyes](animated-tft-eyes/) | Arduino Uno + MCUFRIEND TFT | Animated eyes, blinking, greeting and idle states |
| [TFT Image Transfer](tft-image-transfer/) | Arduino Uno + Python | Send a resized image to a TFT over USB serial |
| [Arduino + Laptop Voice Assistant](laptop-voice-assistant/) | Uno + Windows Python | Sensor events, TFT face and spoken laptop alerts |
| [Ultrasonic Radar](ultrasonic-radar/) | Uno + Python | Servo-scanned HC-SR04 with a desktop radar display |
| [ESP32 Automatic Night Lamp](esp32-night-lamp/) | ESP32 | LDR-based automatic LED control |
| [TFT Touchscreen Calculator](touchscreen-calculator/) | Arduino Uno + MCUFRIEND TFT | Resistive touchscreen arithmetic calculator |

## Shared hardware and software
- Arduino Uno / ESP32 DevKit
- HC-SR04 ultrasonic sensor, IR obstacle sensor, LDR, SG90 servo and LEDs
- MCUFRIEND 2.4-inch TFT shield
- Arduino IDE and the project-specific libraries listed in each README
- Python 3 for the PC companion projects

## Repository conventions
Each project has its own source and README. Python projects include a `requirements.txt`. Vendor libraries are dependencies installed separately rather than duplicated in this repository.

## Verification status
Source-level review and documentation have been prepared. Hardware-dependent projects still require upload and bench testing on the exact board, sensor modules, display revision and wiring. Pin maps and calibration values are documented as assumptions where appropriate.