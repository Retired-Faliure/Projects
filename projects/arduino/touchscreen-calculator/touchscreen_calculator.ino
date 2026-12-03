
#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>
#include <TouchScreen.h>
#include <math.h>
#include <string.h>

MCUFRIEND_kbv tft;

#define YP A3
#define XM A2
#define YM 9
#define XP 8

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

// CALIBRATED USING YOUR FOUR CORNER READINGS
#define TS_MINX 194
#define TS_MAXX 853
#define TS_MINY 346
#define TS_MAXY 930

#define MINPRESSURE 10
#define MAXPRESSURE 1000

#define BLACK  0x0000
#define WHITE  0xFFFF
#define CYAN   0x07FF
#define DARK   0x1082
#define GREY   0x8410
#define GREEN  0x07E0
#define ORANGE 0xFD20
#define RED    0xF800
#define BLUE   0x021F

String current = "0";
String expression = "";

double storedValue = 0;
char operation = 0;

bool newNumber = true;
bool errorState = false;

int screenW, screenH;

struct Button {
  const char *label;
  int x, y, w, h;
  uint16_t color;
};

Button buttons[] = {
  {"AC",  5,  91, 54, 40, RED},
  {"DEL", 63, 91, 54, 40, ORANGE},
  {"%", 121, 91, 54, 40, BLUE},
  {"/", 179, 91, 56, 40, CYAN},

  {"7",   5, 136, 54, 40, DARK},
  {"8",  63, 136, 54, 40, DARK},
  {"9", 121, 136, 54, 40, DARK},
  {"*", 179, 136, 56, 40, BLUE},

  {"4",   5, 181, 54, 40, DARK},
  {"5",  63, 181, 54, 40, DARK},
  {"6", 121, 181, 54, 40, DARK},
  {"-", 179, 181, 56, 40, BLUE},

  {"1",   5, 226, 54, 40, DARK},
  {"2",  63, 226, 54, 40, DARK},
  {"3", 121, 226, 54, 40, DARK},
  {"+", 179, 226, 56, 40, BLUE},

  {"+/-",  5, 271, 54, 40, BLUE},
  {"0",   63, 271, 54, 40, DARK},
  {".",  121, 271, 54, 40, DARK},
  {"=",  179, 271, 56, 40, GREEN}
};

const int buttonCount =
  sizeof(buttons) / sizeof(buttons[0]);

// --------------------------------------------------
// NUMBER FORMATTING
// --------------------------------------------------

String formatNumber(double value) {
  if (isnan(value) || isinf(value))
    return "Error";

  if (fabs(value) < 0.000000001)
    value = 0;

  char buffer[28];
  dtostrf(value, 1, 8, buffer);

  String result(buffer);
  result.trim();

  while (result.indexOf('.') >= 0 &&
         result.endsWith("0")) {
    result.remove(result.length() - 1);
  }

  if (result.endsWith("."))
    result.remove(result.length() - 1);

  return result;
}

// --------------------------------------------------
// DISPLAY
// --------------------------------------------------

void drawButton(Button &b) {
  tft.fillRoundRect(
    b.x, b.y, b.w, b.h, 6, b.color
  );

  tft.drawRoundRect(
    b.x, b.y, b.w, b.h, 6, WHITE
  );

  tft.setTextColor(WHITE);
  tft.setTextSize(2);

  int textWidth = strlen(b.label) * 12;

  tft.setCursor(
    b.x + (b.w - textWidth) / 2,
    b.y + 13
  );

  tft.print(b.label);
}

void drawDisplay() {
  tft.fillRoundRect(5, 5, 230, 78, 8, DARK);

  tft.setTextColor(CYAN);
  tft.setTextSize(1);
  tft.setCursor(14, 12);
  tft.print("CALCULATOR");

  tft.setTextColor(GREY);
  tft.setTextSize(2);
  tft.setCursor(14, 29);

  if (expression.length() > 18)
    tft.print(expression.substring(
      expression.length() - 18
    ));
  else
    tft.print(expression);

  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(14, 54);

  if (current.length() > 12)
    tft.setTextSize(2);

  tft.print(current);
}

void drawScreen() {
  tft.fillScreen(BLACK);
  tft.fillRect(0, 0, 240, 2, CYAN);

  drawDisplay();

  for (int i = 0; i < buttonCount; i++)
    drawButton(buttons[i]);
}

// --------------------------------------------------
// CALCULATOR FUNCTIONS
// --------------------------------------------------

void clearCalculator() {
  current = "0";
  expression = "";
  storedValue = 0;
  operation = 0;
  newNumber = true;
  errorState = false;

  drawScreen();
}

void showError() {
  current = "Error";
  expression = "Invalid operation";
  operation = 0;
  errorState = true;
  newNumber = true;

  drawScreen();
}

void inputNumber(char digit) {
  if (errorState)
    clearCalculator();

  if (newNumber) {
    current = String(digit);
    newNumber = false;
  }
  else if (current.length() < 14) {
    if (current == "0")
      current = String(digit);
    else
      current += digit;
  }

  drawDisplay();
}

void inputDecimal() {
  if (errorState)
    clearCalculator();

  if (newNumber) {
    current = "0.";
    newNumber = false;
  }
  else if (current.indexOf('.') < 0) {
    current += ".";
  }

  drawDisplay();
}

void calculate() {
  if (!operation || errorState || newNumber)
    return;

  double second = current.toDouble();
  double result = 0;

  switch (operation) {
    case '+':
      result = storedValue + second;
      break;

    case '-':
      result = storedValue - second;
      break;

    case '*':
      result = storedValue * second;
      break;

    case '/':
      if (second == 0) {
        showError();
        return;
      }
      result = storedValue / second;
      break;
  }

  expression =
    formatNumber(storedValue) + " " +
    String(operation) + " " +
    formatNumber(second) + " =";

  current = formatNumber(result);

  operation = 0;
  newNumber = true;

  drawDisplay();
}

void setOperation(char op) {
  if (errorState)
    return;

  if (operation && !newNumber)
    calculate();

  storedValue = current.toDouble();
  operation = op;

  expression = current + " " + String(op);
  newNumber = true;

  drawDisplay();
}

void percentage() {
  if (errorState)
    return;

  current = formatNumber(
    current.toDouble() / 100.0
  );

  newNumber = true;
  drawDisplay();
}

void changeSign() {
  if (errorState)
    return;

  current = formatNumber(
    -current.toDouble()
  );

  newNumber = true;
  drawDisplay();
}

void deleteDigit() {
  if (errorState) {
    clearCalculator();
    return;
  }

  // DEL also works after a calculation
  if (newNumber)
    newNumber = false;

  if (current.length() <= 1 ||
      (current.length() == 2 && current[0] == '-')) {
    current = "0";
  }
  else {
    current.remove(current.length() - 1);
  }

  drawDisplay();
}

void handleButton(int i) {
  const char *label = buttons[i].label;

  if (!strcmp(label, "AC"))
    clearCalculator();

  else if (!strcmp(label, "DEL"))
    deleteDigit();

  else if (!strcmp(label, "+/-"))
    changeSign();

  else if (!strcmp(label, "%"))
    percentage();

  else if (!strcmp(label, "."))
    inputDecimal();

  else if (!strcmp(label, "="))
    calculate();

  else if (!strcmp(label, "+"))
    setOperation('+');

  else if (!strcmp(label, "-"))
    setOperation('-');

  else if (!strcmp(label, "*"))
    setOperation('*');

  else if (!strcmp(label, "/"))
    setOperation('/');

  else if (label[0] >= '0' && label[0] <= '9')
    inputNumber(label[0]);
}

// --------------------------------------------------
// TOUCHSCREEN
// --------------------------------------------------

bool getTouch(int &x, int &y) {
  TSPoint p = ts.getPoint();

  // Restore TFT shared pins immediately
  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);

  if (p.z < MINPRESSURE || p.z > MAXPRESSURE)
    return false;

  // Your shield uses normal X and reversed Y
  x = map(p.x, TS_MINX, TS_MAXX, 0, screenW - 1);

  y = map(p.y, TS_MAXY, TS_MINY, 0, screenH - 1);

  x = constrain(x, 0, screenW - 1);
  y = constrain(y, 0, screenH - 1);

  return true;
}

// Wait until stylus is released
void waitForRelease() {
  unsigned long start = millis();

  while (millis() - start < 3000) {
    TSPoint p = ts.getPoint();

    pinMode(XM, OUTPUT);
    pinMode(YP, OUTPUT);

    if (p.z < MINPRESSURE ||
        p.z > MAXPRESSURE) {
      break;
    }

    delay(15);
  }

  delay(120);
}

void readTouch() {
  int x, y;

  if (!getTouch(x, y))
    return;

  Serial.print("Touch: ");
  Serial.print(x);
  Serial.print(", ");
  Serial.println(y);

  for (int i = 0; i < buttonCount; i++) {
    Button &b = buttons[i];

    if (x >= b.x && x < b.x + b.w &&
        y >= b.y && y < b.y + b.h) {

      // Visual feedback
      tft.drawRoundRect(
        b.x, b.y, b.w, b.h, 6, WHITE
      );

      handleButton(i);

      // Prevent repeated activation
      waitForRelease();

      return;
    }
  }

  // Ignore touches outside the keypad
  waitForRelease();
}

// --------------------------------------------------
// SETUP
// --------------------------------------------------

void setup() {
  Serial.begin(9600);

  uint16_t ID = tft.readID();

  if (ID == 0xD3D3 || ID == 0x0000)
    ID = 0x9341;

  tft.begin(ID);
  tft.setRotation(0);

  screenW = tft.width();
  screenH = tft.height();

  drawScreen();

  Serial.println("Calculator ready");
  Serial.print("Screen: ");
  Serial.print(screenW);
  Serial.print(" x ");
  Serial.println(screenH);
}

// --------------------------------------------------
// MAIN LOOP
// --------------------------------------------------

void loop() {
  readTouch();
  delay(25);
}

