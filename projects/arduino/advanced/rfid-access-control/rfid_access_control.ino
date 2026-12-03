#include <LiquidCrystal.h>
#include <string.h>

// Serial-output RFID reader + LCD + indicator LEDs + relay module.
LiquidCrystal lcd(13, 12, 11, 10, 9, 8);
const byte RED_LED = 5;
const byte GREEN_LED = 6;
const byte BUZZER = 7;
const byte RELAY = 4;
const byte UID_LENGTH = 12;
const unsigned long UNLOCK_MS = 5000;

// Replace these sample values with the UID strings from your own reader.
// Keep each UID as exactly 12 characters; do not publish real users' card IDs.
const char *AUTHORIZED_UIDS[] = {
  "000000000000",
  "111111111111"
};
const byte AUTHORIZED_COUNT = sizeof(AUTHORIZED_UIDS) / sizeof(AUTHORIZED_UIDS[0]);

char uidBuffer[UID_LENGTH + 1];
byte uidIndex = 0;
unsigned long unlockedAt = 0;
bool isUnlocked = false;

bool isAuthorized(const char *uid) {
  for (byte i = 0; i < AUTHORIZED_COUNT; ++i) {
    if (strcmp(AUTHORIZED_UIDS[i], "000000000000") == 0 ||
        strcmp(AUTHORIZED_UIDS[i], "111111111111") == 0) continue;
    if (strcmp(uid, AUTHORIZED_UIDS[i]) == 0) return true;
  }
  return false;
}

void lockDoor() {
  digitalWrite(RELAY, HIGH); // Assumes active-LOW relay module.
  digitalWrite(GREEN_LED, LOW);
  isUnlocked = false;
}

void processCard() {
  uidBuffer[UID_LENGTH] = '\0';
  lcd.clear();
  lcd.setCursor(0, 0);
  if (isAuthorized(uidBuffer)) {
    lcd.print("ACCESS GRANTED");
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);
    digitalWrite(RELAY, LOW);
    unlockedAt = millis();
    isUnlocked = true;
  } else {
    lcd.print("ACCESS DENIED");
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
    delay(250);
    digitalWrite(BUZZER, LOW);
    digitalWrite(RED_LED, LOW);
  }
  lcd.setCursor(0, 1);
  lcd.print("UID: ");
  for (byte i = 0; i < 12; ++i) lcd.print(uidBuffer[i]);
  delay(1000);
  lcd.clear();
  lcd.print("Scan your card");
}

void setup() {
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RELAY, OUTPUT);
  lockDoor();
  Serial.begin(9600);
  lcd.begin(20, 4);
  lcd.print("RFID ACCESS DEMO");
  lcd.setCursor(0, 1);
  lcd.print("Scan your card");
}

void loop() {
  while (Serial.available() > 0) {
    const char ch = (char)Serial.read();
    if (ch == '\r' || ch == '\n' || ch == ' ') continue;
    if (uidIndex < UID_LENGTH) uidBuffer[uidIndex++] = ch;
    if (uidIndex == UID_LENGTH) {
      processCard();
      uidIndex = 0;
    }
  }
  if (isUnlocked && millis() - unlockedAt >= UNLOCK_MS) lockDoor();
}
