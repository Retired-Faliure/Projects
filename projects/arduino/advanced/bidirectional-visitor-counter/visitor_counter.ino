// Two break-beam / IR sensors at a doorway and one common-cathode 7-segment display.
// Sensor A then B = entry; B then A = exit. Adjust sensor polarity if needed.
const byte SENSOR_A = 12;
const byte SENSOR_B = 13;
const byte SEGMENTS[7] = {4, 5, 7, 8, 9, 11, 10}; // a,b,c,d,e,f,g
const byte MAX_COUNT = 9;

const byte DIGITS[10][7] = {
  {1,1,1,1,1,1,0}, {0,1,1,0,0,0,0}, {1,1,0,1,1,0,1},
  {1,1,1,1,0,0,1}, {0,1,1,0,0,1,1}, {1,0,1,1,0,1,1},
  {1,0,1,1,1,1,1}, {1,1,1,0,0,0,0}, {1,1,1,1,1,1,1},
  {1,1,1,1,0,1,1}
};

byte people = 0;
byte sequenceState = 0; // 0 idle, 1 A seen first, 2 B seen first
unsigned long sequenceStarted = 0;
const unsigned long SEQUENCE_TIMEOUT_MS = 1500;

void displayCount() {
  for (byte i = 0; i < 7; ++i) digitalWrite(SEGMENTS[i], DIGITS[people][i] ? HIGH : LOW);
}

void setup() {
  pinMode(SENSOR_A, INPUT_PULLUP);
  pinMode(SENSOR_B, INPUT_PULLUP);
  for (byte pin : SEGMENTS) pinMode(pin, OUTPUT);
  displayCount();
  Serial.begin(9600);
}

void loop() {
  const bool aBlocked = digitalRead(SENSOR_A) == LOW;
  const bool bBlocked = digitalRead(SENSOR_B) == LOW;
  const unsigned long now = millis();

  if (sequenceState != 0 && now - sequenceStarted > SEQUENCE_TIMEOUT_MS) sequenceState = 0;

  if (sequenceState == 0) {
    if (aBlocked && !bBlocked) { sequenceState = 1; sequenceStarted = now; }
    else if (bBlocked && !aBlocked) { sequenceState = 2; sequenceStarted = now; }
  } else if (sequenceState == 1 && bBlocked) {
    if (people < MAX_COUNT) ++people;
    sequenceState = 0;
    Serial.print("ENTRY,"); Serial.println(people);
    displayCount();
  } else if (sequenceState == 2 && aBlocked) {
    if (people > 0) --people;
    sequenceState = 0;
    Serial.print("EXIT,"); Serial.println(people);
    displayCount();
  }
  delay(10);
}
