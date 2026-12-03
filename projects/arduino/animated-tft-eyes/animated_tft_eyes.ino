
#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>

MCUFRIEND_kbv tft;

#define BLACK  0x0000
#define WHITE  0xFFFF
#define CYAN   0x07FF
#define NAVY   0x000C
#define BLUE   0x0188
#define GREEN  0x07E0
#define GREY   0x7BEF

struct Eye {
  int x;
  int y;
  int pupilX;
  int pupilY;
  int targetX;
  int targetY;
  bool closed;
};

Eye leftEye  = {105, 105, 105, 105, 105, 105, false};
Eye rightEye = {215, 105, 215, 105, 215, 105, false};

enum Mode {
  INTRO,
  LOOKING,
  GREETING,
  RETURNING,
  IDLE
};

Mode mode = INTRO;

unsigned long modeStart;
unsigned long lastUpdate;
unsigned long idleStart;
unsigned long nextBlink;

bool greetingDrawn = false;
bool greetingVisible = false;

// Draw one eye's stationary background
void drawEyeBase(Eye &e) {

  tft.fillRoundRect(
    e.x - 46, e.y - 51,
    92, 102, 22, BLUE
  );

  tft.fillRoundRect(
    e.x - 41, e.y - 46,
    82, 92, 19, CYAN
  );
}

// Draw pupil at its current position
void drawPupil(Eye &e) {

  tft.fillCircle(e.pupilX, e.pupilY, 14, NAVY);
  tft.fillCircle(e.pupilX, e.pupilY, 7, BLACK);

  tft.fillCircle(
    e.pupilX - 5,
    e.pupilY - 6,
    4,
    WHITE
  );
}

// Draw both eyes initially
void initializeEyes() {

  drawEyeBase(leftEye);
  drawEyeBase(rightEye);

  drawPupil(leftEye);
  drawPupil(rightEye);
}

// Move pupil without redrawing the eye
void updatePupil(Eye &e) {

  int oldX = e.pupilX;
  int oldY = e.pupilY;

  e.pupilX += (e.targetX - e.pupilX) / 4;
  e.pupilY += (e.targetY - e.pupilY) / 4;

  if (abs(e.targetX - e.pupilX) < 2)
    e.pupilX = e.targetX;

  if (abs(e.targetY - e.pupilY) < 2)
    e.pupilY = e.targetY;

  if (oldX == e.pupilX && oldY == e.pupilY)
    return;

  // Restore only the old pupil area
  tft.fillCircle(oldX, oldY, 16, CYAN);

  // Draw the new pupil
  drawPupil(e);
}

// Set eye movement
void look(int dx, int dy) {

  leftEye.targetX = leftEye.x + dx;
  leftEye.targetY = leftEye.y + dy;

  rightEye.targetX = rightEye.x + dx;
  rightEye.targetY = rightEye.y + dy;
}

// Blink without clearing the screen
void blinkEyes(bool closeEyes) {

  if (leftEye.closed == closeEyes)
    return;

  leftEye.closed = closeEyes;
  rightEye.closed = closeEyes;

  if (closeEyes) {

    tft.fillRoundRect(
      59, 59, 92, 102, 22, BLACK
    );

    tft.fillRoundRect(
      169, 59, 92, 102, 22, BLACK
    );

  } else {

    drawEyeBase(leftEye);
    drawEyeBase(rightEye);

    drawPupil(leftEye);
    drawPupil(rightEye);
  }
}

// Static header
void drawHeader() {

  tft.fillRect(0, 0, 320, 27, NAVY);

  tft.setTextColor(CYAN);
  tft.setTextSize(2);
  tft.setCursor(8, 6);
  tft.print("ARDUINO AI");

  tft.fillCircle(301, 13, 5, GREEN);
}

// Static greeting
void drawGreeting() {

  tft.fillRect(0, 177, 320, 63, BLACK);

  tft.drawFastHLine(20, 179, 280, CYAN);

  tft.setTextColor(CYAN);
  tft.setTextSize(2);
  tft.setCursor(53, 185);
  tft.print("GOOD EVENING!");

  tft.setTextColor(WHITE);
  tft.setTextSize(1);

  tft.setCursor(48, 207);
  tft.print("I AM ARDUINO, YOUR ROBOTICS");

  tft.setCursor(103, 221);
  tft.print("BOARD. NICE TO MEET YOU!");

  greetingVisible = true;
}

// Start animation phase
void changeMode(Mode m) {

  mode = m;
  modeStart = millis();
}

// Arduino setup
void setup() {

  uint16_t ID = tft.readID();

  if (ID == 0xD3D3 || ID == 0x0000)
    ID = 0x9341;

  tft.begin(ID);
  tft.setRotation(1);

  // Full-screen drawing happens ONLY at startup
  tft.fillScreen(BLACK);

  drawHeader();
  initializeEyes();

  changeMode(INTRO);

  nextBlink = millis() + 3500;
  lastUpdate = millis();
}

// Main loop
void loop() {

  unsigned long now = millis();

  if (now - lastUpdate < 40)
    return;

  lastUpdate = now;

  unsigned long elapsed = now - modeStart;

  // INTRO
  if (mode == INTRO) {

    look(0, 0);

    if (elapsed > 1300)
      changeMode(LOOKING);
  }

  // LOOKING AROUND
  else if (mode == LOOKING) {

    unsigned long step = elapsed / 700;

    switch (step) {

      case 0: look(-13, 0); break;
      case 1: look(13, 0); break;
      case 2: look(0, -10); break;
      default: look(0, 0); break;
    }

    if (elapsed > 2800) {

      changeMode(GREETING);

      if (!greetingDrawn) {
        drawGreeting();
        greetingDrawn = true;
      }
    }
  }

  // GREETING
  else if (mode == GREETING) {

    look(0, 0);

    if (elapsed > 6500)
      changeMode(RETURNING);
  }

  // RETURN TO CENTRE
  else if (mode == RETURNING) {

    look(0, 0);

    if (elapsed > 1200) {

      changeMode(IDLE);
      idleStart = now;
    }
  }

  // IDLE
  else if (mode == IDLE) {

    unsigned long step = (now - idleStart) / 1800;

    switch (step % 5) {

      case 0: look(0, 0); break;
      case 1: look(-12, 0); break;
      case 2: look(12, 0); break;
      case 3: look(0, -9); break;
      case 4: look(0, 5); break;
    }
  }

  // Smooth pupil movement
  if (!leftEye.closed) {
    updatePupil(leftEye);
    updatePupil(rightEye);
  }

  // Periodic blinking
  if (now >= nextBlink) {

    if (!leftEye.closed) {

      blinkEyes(true);
      nextBlink = now + 140;
      
    } else {

      blinkEyes(false);
      nextBlink = now + 3500;
    }
  }

  // First greeting only, then leave it visible
}

