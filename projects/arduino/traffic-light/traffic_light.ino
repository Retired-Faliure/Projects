const int RED = 11;
const int YELLOW = 12;
const int GREEN = 13;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
}

void loop() {
  // Green: go
  digitalWrite(GREEN, HIGH);
  delay(5000);
  digitalWrite(GREEN, LOW);

  // Yellow: get ready to stop
  digitalWrite(YELLOW, HIGH);
  delay(2000);
  digitalWrite(YELLOW, LOW);

  // Red: stop
  digitalWrite(RED, HIGH);
  delay(5000);
  digitalWrite(RED, LOW);
}
