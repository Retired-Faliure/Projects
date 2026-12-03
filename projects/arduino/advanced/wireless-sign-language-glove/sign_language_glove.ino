#include <SoftwareSerial.h>

// Configurable sensor-glove demonstration. Tune thresholds for your own sensors.
SoftwareSerial Bluetooth(2, 3); // Arduino RX, TX -> module TX, RX (use a divider on module RX if required)
const byte FLEX_PINS[3] = {A0, A1, A3};
const byte FSR_PINS[2] = {A5, A7}; // A7 requires an Arduino Mega 2560
const int FLEX_BEND_THRESHOLD[3] = {300, 300, 300};
const int FSR_PRESS_THRESHOLD[2] = {400, 400};
const unsigned long SAMPLE_INTERVAL_MS = 100;

unsigned long lastSampleAt = 0;
uint8_t lastSentPattern = 0xFF;

uint8_t readPattern(int readings[5]) {
  uint8_t pattern = 0;
  for (byte i = 0; i < 3; ++i) {
    readings[i] = analogRead(FLEX_PINS[i]);
    if (readings[i] > FLEX_BEND_THRESHOLD[i]) pattern |= (1U << i);
  }
  for (byte i = 0; i < 2; ++i) {
    readings[i + 3] = analogRead(FSR_PINS[i]);
    if (readings[i + 3] > FSR_PRESS_THRESHOLD[i]) pattern |= (1U << (i + 3));
  }
  return pattern;
}

const char *wordForPattern(uint8_t pattern) {
  // Example mappings only. Calibrate your own hand positions and edit these cases.
  switch (pattern) {
    case 0b00001: return "HELP";
    case 0b00010: return "WATER";
    case 0b00100: return "FOOD";
    case 0b01000: return "DOCTOR";
    case 0b10000: return "EMERGENCY";
    default: return nullptr;
  }
}

void setup() {
  Serial.begin(9600);
  Bluetooth.begin(9600);
  for (byte pin : FLEX_PINS) pinMode(pin, INPUT);
  for (byte pin : FSR_PINS) pinMode(pin, INPUT);
  Serial.println("Glove ready. Tune threshold arrays for your sensors.");
}

void loop() {
  if (millis() - lastSampleAt < SAMPLE_INTERVAL_MS) return;
  lastSampleAt = millis();

  int readings[5];
  const uint8_t pattern = readPattern(readings);
  Serial.print("F1:"); Serial.print(readings[0]);
  Serial.print(" F2:"); Serial.print(readings[1]);
  Serial.print(" F3:"); Serial.print(readings[2]);
  Serial.print(" P1:"); Serial.print(readings[3]);
  Serial.print(" P2:"); Serial.print(readings[4]);
  Serial.print(" pattern:"); Serial.println(pattern, BIN);

  const char *word = wordForPattern(pattern);
  if (word != nullptr && pattern != lastSentPattern) {
    Bluetooth.println(word);
    Serial.print("Recognized example gesture: ");
    Serial.println(word);
  }
  lastSentPattern = pattern;
}
