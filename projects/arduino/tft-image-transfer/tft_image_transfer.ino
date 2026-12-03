
#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>

MCUFRIEND_kbv tft;

// 240 RGB565 pixels = 480 bytes
uint16_t rowBuffer[240];

void setup() {
  Serial.begin(115200);

  uint16_t ID = tft.readID();

  Serial.print("TFT ID: ");
  Serial.println(ID, HEX);

  if (ID == 0xD3D3 || ID == 0x0000 ||
      ID == 0xFFFF) {
    ID = 0x9341;
  }

  tft.begin(ID);
  tft.setRotation(0);

  tft.fillScreen(0x0000);

  Serial.println("READY");
}

void loop() {

  // Wait for start command
  if (Serial.available() && Serial.read() == 'S') {

    for (int y = 0; y < 320; y++) {

      // Receive one complete row
      size_t received = Serial.readBytes(
        (char*)rowBuffer,
        sizeof(rowBuffer)
      );

      if (received != sizeof(rowBuffer)) {
        Serial.println("ERROR");
        return;
      }

      // Select the current screen row
      tft.setAddrWindow(0, y, 239, y);

      // Send 240 RGB565 pixels to TFT
      tft.pushColors(rowBuffer, 240, true);

      // Acknowledge completed row
      Serial.write('K');
    }

    Serial.println("DONE");
  }
}

