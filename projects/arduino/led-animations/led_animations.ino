const int RED = 11;      // PWM pin (moved from 8)
const int YELLOW = 9;
const int GREEN = 10;
const int LEDS[3] = {RED, YELLOW, GREEN};

void setAll(int r, int y, int g) {
  analogWrite(RED, r);
  analogWrite(YELLOW, y);
  analogWrite(GREEN, g);
}

// 1. Breathing: all LEDs fade in and out together
void breathe() {
  for (int n = 0; n < 3; n++) {
    for (int b = 0; b <= 255; b += 5) { setAll(b, b, b); delay(12); }
    for (int b = 255; b >= 0; b -= 5) { setAll(b, b, b); delay(12); }
  }
}

// 2. Wave: a smooth brightness wave rolls across the three LEDs
void wave() {
  for (int deg = 0; deg < 360 * 4; deg += 6) {
    for (int i = 0; i < 3; i++) {
      float s = (sin((deg - i * 70) * PI / 180.0) + 1) / 2;
      analogWrite(LEDS[i], (int)(s * s * 255));
    }
    delay(15);
  }
  setAll(0, 0, 0);
}

// 3. SOS in Morse code on yellow
void dot()  { analogWrite(YELLOW, 255); delay(200); analogWrite(YELLOW, 0); delay(200); }
void dash() { analogWrite(YELLOW, 255); delay(600); analogWrite(YELLOW, 0); delay(200); }
void sos() {
  for (int i = 0; i < 3; i++) dot();
  delay(400);
  for (int i = 0; i < 3; i++) dash();
  delay(400);
  for (int i = 0; i < 3; i++) dot();
  delay(1500);
}

// 4. Binary counter: counts 0 to 7 (red = 4, yellow = 2, green = 1)
void binaryCount() {
  for (int n = 0; n < 8; n++) {
    setAll((n & 4) ? 255 : 0, (n & 2) ? 255 : 0, (n & 1) ? 255 : 0);
    delay(500);
  }
  setAll(0, 0, 0);
}

// 5. Knight Rider: bright head with fading trail, bouncing back and forth
void knightRider() {
  int order[4] = {0, 1, 2, 1};
  for (int rep = 0; rep < 6; rep++) {
    for (int s = 0; s < 4; s++) {
      for (int b = 255; b > 0; b -= 25) {
        setAll(0, 0, 0);
        analogWrite(LEDS[order[s]], b);
        delay(12);
      }
    }
  }
  setAll(0, 0, 0);
}

// 6. Countdown: green holds, then blinks faster and faster, ends on red
void countdown() {
  setAll(0, 0, 255); delay(3000);
  for (int d = 400; d >= 60; d -= 60) {
    setAll(0, 0, 255); delay(d);
    setAll(0, 0, 0);   delay(d);
  }
  setAll(0, 255, 0); delay(800);
  setAll(255, 0, 0); delay(3000);
  setAll(0, 0, 0);
}

void setup() {
  for (int i = 0; i < 3; i++) pinMode(LEDS[i], OUTPUT);
}

void loop() {
  breathe();
  wave();
  sos();
  binaryCount();
  knightRider();
  countdown();
}
