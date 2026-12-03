#include <Servo.h>
#include <LiquidCrystal.h>

// Arduino Uno + 20x4 LCD + six active-LOW IR slot sensors + entry/exit sensors.
LiquidCrystal lcd(A4, A5, A3, A2, A1, A0);
Servo gate;

const byte ENTRY_SENSOR = 2;
const byte EXIT_SENSOR = 4;
const byte SLOT_SENSORS[6] = {5, 6, 7, 8, 9, 10};
const byte GATE_SERVO_PIN = 3;
const byte GATE_CLOSED = 90;
const byte GATE_OPEN = 180;
const unsigned long GATE_OPEN_MS = 1800;

bool gateIsOpen = false;
unsigned long gateOpenedAt = 0;
bool previousEntry = HIGH;
bool previousExit = HIGH;

byte occupiedSlots() {
  byte occupied = 0;
  for (byte i = 0; i < 6; ++i) {
    if (digitalRead(SLOT_SENSORS[i]) == LOW) ++occupied;
  }
  return occupied;
}

void openGate() {
  gate.write(GATE_OPEN);
  gateIsOpen = true;
  gateOpenedAt = millis();
}

void drawStatus(byte occupied) {
  lcd.setCursor(0, 0);
  lcd.print("Free: ");
  lcd.print(6 - occupied);
  lcd.print(" / 6          ");
  for (byte i = 0; i < 6; ++i) {
    const byte col = (i % 2) * 10;
    const byte row = 1 + (i / 2);
    lcd.setCursor(col, row);
    lcd.print("S"); lcd.print(i + 1); lcd.print(":");
    lcd.print(digitalRead(SLOT_SENSORS[i]) == LOW ? "FULL " : "FREE ");
  }
}

void setup() {
  for (byte i = 0; i < 6; ++i) pinMode(SLOT_SENSORS[i], INPUT_PULLUP);
  pinMode(ENTRY_SENSOR, INPUT_PULLUP);
  pinMode(EXIT_SENSOR, INPUT_PULLUP);
  gate.attach(GATE_SERVO_PIN);
  gate.write(GATE_CLOSED);
  lcd.begin(20, 4);
  lcd.clear();
  lcd.print("SMART PARKING DEMO");
}

void loop() {
  const bool entryNow = digitalRead(ENTRY_SENSOR);
  const bool exitNow = digitalRead(EXIT_SENSOR);
  const byte occupied = occupiedSlots();

  // Trigger only on a new active-LOW edge to avoid repeated counting.
  if (previousEntry == HIGH && entryNow == LOW) {
    if (occupied < 6) openGate();
    else {
      lcd.setCursor(0, 0);
      lcd.print("PARKING FULL        ");
    }
  }
  if (previousExit == HIGH && exitNow == LOW) openGate();

  previousEntry = entryNow;
  previousExit = exitNow;

  if (gateIsOpen && millis() - gateOpenedAt >= GATE_OPEN_MS) {
    gate.write(GATE_CLOSED);
    gateIsOpen = false;
  }
  drawStatus(occupied);
  delay(40);
}
