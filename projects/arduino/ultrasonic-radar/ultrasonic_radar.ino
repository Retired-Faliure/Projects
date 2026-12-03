#include <Servo.h>

// HC-SR04 + servo radar firmware. Serial protocol: angle,distance_cm

const uint8_t TRIG_PIN = 9;
const uint8_t ECHO_PIN = 10;
const uint8_t SERVO_PIN = 11;
const unsigned long ECHO_TIMEOUT_US = 25000UL;
const int NO_ECHO = 400;

Servo scanner;
int angle = 0;
int direction = 2;

int readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  const unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return NO_ECHO;
  const int cm = (int)(duration * 0.0343f / 2.0f);
  return (cm > 0) ? cm : NO_ECHO;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  scanner.attach(SERVO_PIN);
  scanner.write(angle);
  delay(400);
}

void loop() {
  scanner.write(angle);
  delay(35); // allow servo to settle before measuring
  const int distance = readDistanceCm();

  Serial.print(angle);
  Serial.print(',');
  Serial.println(distance);

  angle += direction;
  if (angle >= 180) {
    angle = 180;
    direction = -2;
  } else if (angle <= 0) {
    angle = 0;
    direction = 2;
  }
}
