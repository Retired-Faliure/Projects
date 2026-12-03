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

## Advanced project collection

Ten additional projects curated from the larger uploaded collection. Each project has its own folder, source, and setup guide.

| Project | Platform | What it demonstrates |
|---|---|---|
| [ESP32 Gesture-Controlled Mecanum Rover](advanced/gesture-mecanum-rover/) | 2 × ESP32 | MPU6050 gesture input, ESP-NOW wireless link, four-wheel mecanum motion |
| [Wireless Sign-Language Glove Prototype](advanced/wireless-sign-language-glove/) | Arduino Mega | Flex sensors, FSRs, threshold-based gesture vocabulary, Bluetooth serial |
| [Smart Weighing Scale](advanced/smart-weighing-scale/) | Uno + HX711 + Python | Load-cell measurement, stable sample detection, InfluxDB logging |
| [Fingerprint Attendance Terminal](advanced/fingerprint-attendance/) | Arduino Uno | Fingerprint enrollment/lookup, LCD menu, EEPROM ID tracking |
| [RFID Access-Control Demonstrator](advanced/rfid-access-control/) | Arduino Uno | UID allowlist, LCD, indicators, timed relay output |
| [Dual-Axis Solar Tracker](advanced/dual-axis-solar-tracker/) | Arduino Uno | Four-LDR tracking, dual servos, INA219 current measurement |
| [Six-Slot Smart Parking Demonstrator](advanced/six-slot-smart-parking/) | Arduino Uno | Six occupancy sensors, LCD status, timed servo barrier |
| [Bidirectional Visitor Counter](advanced/bidirectional-visitor-counter/) | Arduino Uno | Two-sensor direction detection and seven-segment count |
| [Follow-Me Robot](advanced/follow-me-robot/) | Arduino Uno | IR sensing, ultrasonic range checks, four-motor drive |
| [GSM Four-Load Controller](advanced/gsm-four-load-controller/) | Arduino Uno + GSM | SMS-controlled relay channels, authorized sender check, EEPROM state |

### Curated collection notes
- Ten distinct projects were selected from the uploaded archive; duplicate radar examples and simple single-component exercises were not repeated.
- Personal phone numbers and the original receiver ESP32 MAC address were removed or replaced with configuration placeholders.
- Project documentation records required libraries, wiring assumptions, limitations, and verification status.
- Source-level review is not the same as compiling or testing on hardware. Each build still needs a board-specific upload and bench test.

For the ten advanced projects, each project folder includes a dedicated `WIRING_AND_TESTING.md` with a Mermaid wiring overview, pin map, power notes and staged hardware checklist.
