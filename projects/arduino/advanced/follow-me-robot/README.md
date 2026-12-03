# Follow-Me Robot

A four-wheel mobile robot that combines two side-facing IR sensors with an ultrasonic range sensor. It follows a nearby target within a configurable distance band and stops or reverses when the target is too close.

## Hardware
- Arduino Uno
- Adafruit Motor Shield V1-compatible board and four DC motors
- HC-SR04 ultrasonic sensor
- Two digital IR obstacle/line sensors
- Servo for sensor scanning mount (D10)

## Pin map
| Signal | Arduino pin |
|---|---:|
| Left / right IR | A0 / A3 |
| Ultrasonic TRIG / ECHO | A2 / A1 |
| Servo signal | D10 |
| Motors | Motor Shield ports M1–M4 |

## Setup
Install the Adafruit Motor Shield V1 library (`AFMotor`) and Servo library. Check the IR sensor output polarity and adjust the threshold logic for your modules. Use a separate motor supply and common ground.

## Reliability improvements
The ultrasonic read now has a timeout. A missing echo is treated as an unknown measurement and stops the motors rather than being interpreted as a close target.

## Safety
This is a small educational robot, not a human-following or safety-rated autonomous system. Test at low speed in a clear area.

## Verification
Source reviewed; no motor shield or chassis test has been performed.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
