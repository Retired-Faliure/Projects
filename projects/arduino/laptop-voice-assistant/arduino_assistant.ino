/*
  ARDUINO + LAPTOP VOICE ASSISTANT
  Board: Arduino Uno
  Display: MCUFRIEND-style 2.4" TFT, controller previously identified as 0x9341
  Libraries: MCUFRIEND_kbv, Adafruit_GFX, Servo (built into Arduino AVR core)

  Serial protocol to Python:
    EVT:BOOT
    EVT:IR
    EVT:NEAR
    EVT:DARK
    EVT:IDLE

  IMPORTANT:
  - TFT shield uses most Uno pins. This sketch assumes the common MCUFRIEND Uno
    shield pin map and that touch + microSD are NOT being used.
  - D0/D1 are reserved for USB serial communication with the laptop.
  - D10-D13 and A5 are used for external hardware.
*/

#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>
#include <Servo.h>

MCUFRIEND_kbv tft;
Servo scanServo;

// ---------- PIN MAP ----------
const uint8_t SERVO_PIN = 10;
const uint8_t TRIG_PIN  = 11;
const uint8_t ECHO_PIN  = 12;
const uint8_t IR_PIN    = 13;

// Set to 1 only after wiring an LDR module AO output to A5,
// or a bare LDR + 10kΩ resistor voltage divider to A5.
#define USE_LDR 0
const uint8_t LDR_PIN = A5;

// ---------- SENSOR CONFIGURATION ----------
const bool IR_ACTIVE_LOW = true;      // Common for digital IR obstacle modules
const int NEAR_ENTER_CM = 35;         // Enter "near" state at/below this distance
const int NEAR_EXIT_CM  = 48;         // Leave "near" state above this distance
const int DARK_ENTER    = 350;        // Calibrate for your LDR wiring/module
const int DARK_EXIT     = 420;        // Hysteresis prevents flickering

// ---------- SERVO SCAN ----------
int servoAngle = 45;
int servoDirection = 2;
unsigned long lastServoMove = 0;
const unsigned long SERVO_STEP_MS = 35;

// ---------- SENSOR TIMERS ----------
unsigned long lastPing = 0;
const unsigned long PING_INTERVAL_MS = 140;
unsigned long lastDisplayRefresh = 0;

// ---------- STATE ----------
enum AssistantEvent {
  EVENT_BOOT,
  EVENT_IR,
  EVENT_NEAR,
  EVENT_DARK,
  EVENT_IDLE
};

AssistantEvent currentEvent = EVENT_BOOT;
bool nearActive = false;
bool darkActive = false;
int lastDistanceCm = -1;
int lastLdrValue = -1;

const uint16_t C_BLACK  = 0x0000;
const uint16_t C_WHITE  = 0xFFFF;
const uint16_t C_CYAN   = 0x07FF;
const uint16_t C_BLUE   = 0x001F;
const uint16_t C_GREEN  = 0x07E0;
const uint16_t C_YELLOW = 0xFFE0;
const uint16_t C_RED    = 0xF800;
const uint16_t C_GREY   = 0x8410;

const char* eventName(AssistantEvent e) {
  switch (e) {
    case EVENT_BOOT: return "BOOT";
    case EVENT_IR:   return "IR";
    case EVENT_NEAR: return "NEAR";
    case EVENT_DARK: return "DARK";
    default:         return "IDLE";
  }
}

const char* eventMessage(AssistantEvent e) {
  switch (e) {
    case EVENT_BOOT: return "Hello! I am online. My sensors are ready.";
    case EVENT_IR:   return "Motion detected nearby.";
    case EVENT_NEAR: return "An object is approaching. Please be careful.";
    case EVENT_DARK: return "It is getting dark. Night awareness is active.";
    default:         return "Area clear. I am watching.";
  }
}

uint16_t eventColor(AssistantEvent e) {
  switch (e) {
    case EVENT_IR:   return C_RED;
    case EVENT_NEAR: return C_YELLOW;
    case EVENT_DARK: return C_BLUE;
    default:         return C_CYAN;
  }
}

void drawFace() {
  // Draw a simple face once; only the message area is refreshed later.
  tft.fillScreen(C_BLACK);
  tft.fillRoundRect(18, 12, 284, 125, 18, 0x1082);
  tft.drawRoundRect(18, 12, 284, 125, 18, C_CYAN);

  // Eyes
  tft.fillRoundRect(72, 42, 62, 55, 18, C_WHITE);
  tft.fillRoundRect(186, 42, 62, 55, 18, C_WHITE);
  tft.fillCircle(103, 69, 13, C_BLUE);
  tft.fillCircle(217, 69, 13, C_BLUE);
  tft.fillCircle(107, 64, 4, C_WHITE);
  tft.fillCircle(221, 64, 4, C_WHITE);

  // Smile
  tft.drawLine(130, 111, 142, 117, C_CYAN);
  tft.drawLine(142, 117, 154, 117, C_CYAN);
  tft.drawLine(154, 117, 166, 111, C_CYAN);

  tft.setTextColor(C_CYAN, C_BLACK);
  tft.setTextSize(1);
  tft.setCursor(8, 226);
  tft.print("UNO ASSISTANT  |  LAPTOP VOICE LINK");
}

void drawWrappedMessage(const char* msg) {
  tft.fillRect(0, 148, 320, 74, C_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(C_WHITE, C_BLACK);

  String text = String(msg);
  int cursorY = 153;
  const int maxChars = 25;

  while (text.length() > 0 && cursorY < 218) {
    int cut = text.length();
    if (cut > maxChars) {
      cut = maxChars;
      int spaceAt = text.lastIndexOf(' ', cut);
      if (spaceAt > 0) cut = spaceAt;
    }

    String line = text.substring(0, cut);
    line.trim();
    tft.setCursor(8, cursorY);
    tft.print(line);
    cursorY += 22;

    text = text.substring(cut);
    text.trim();
  }
}

void showEvent(AssistantEvent e) {
  tft.fillRect(0, 138, 320, 10, C_BLACK);
  tft.fillRect(0, 138, 320, 4, eventColor(e));
  drawWrappedMessage(eventMessage(e));
}

void emitEvent(AssistantEvent e) {
  Serial.print("EVT:");
  Serial.println(eventName(e));
  showEvent(e);
}

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 18ms timeout limits blocking and is enough for roughly 3m.
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 18000UL);
  if (duration == 0) return -1;
  return (long)(duration * 0.0343 / 2.0);
}

bool readIrDetected() {
  int value = digitalRead(IR_PIN);
  return IR_ACTIVE_LOW ? (value == LOW) : (value == HIGH);
}

void updateServo(unsigned long now) {
  if (now - lastServoMove < SERVO_STEP_MS) return;
  lastServoMove = now;

  servoAngle += servoDirection;
  if (servoAngle >= 135) {
    servoAngle = 135;
    servoDirection = -2;
  } else if (servoAngle <= 45) {
    servoAngle = 45;
    servoDirection = 2;
  }
  scanServo.write(servoAngle);
}

void updateSensors(unsigned long now) {
  if (now - lastPing < PING_INTERVAL_MS) return;
  lastPing = now;

  lastDistanceCm = (int)readDistanceCm();

  if (lastDistanceCm > 0) {
    if (!nearActive && lastDistanceCm <= NEAR_ENTER_CM) nearActive = true;
    if (nearActive && lastDistanceCm >= NEAR_EXIT_CM) nearActive = false;
  }

#if USE_LDR
  lastLdrValue = analogRead(LDR_PIN);
  if (!darkActive && lastLdrValue < DARK_ENTER) darkActive = true;
  if (darkActive && lastLdrValue > DARK_EXIT) darkActive = false;
#endif
}

AssistantEvent chooseEvent() {
  // Priority: IR event > ultrasonic proximity > darkness > idle.
  if (readIrDetected()) return EVENT_IR;
  if (nearActive) return EVENT_NEAR;
#if USE_LDR
  if (darkActive) return EVENT_DARK;
#endif
  return EVENT_IDLE;
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT);

  scanServo.attach(SERVO_PIN);
  scanServo.write(90);

  uint16_t id = tft.readID();
  if (id == 0xD3D3 || id == 0xFFFF || id == 0x0000) {
    id = 0x9341; // Your previously reported controller ID
  }
  tft.begin(id);
  tft.setRotation(1); // Landscape: usually 320 x 240
  drawFace();

#if USE_LDR
  pinMode(LDR_PIN, INPUT);
#endif

  currentEvent = EVENT_BOOT;
  emitEvent(EVENT_BOOT);
}

void loop() {
  unsigned long now = millis();

  updateServo(now);
  updateSensors(now);

  AssistantEvent nextEvent = chooseEvent();
  if (nextEvent != currentEvent) {
    currentEvent = nextEvent;
    emitEvent(currentEvent);
  }
}

