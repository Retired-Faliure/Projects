# TFT Image Transfer (Arduino + Python)

Streams a JPEG image converted to RGB565 pixels from a Windows PC to a 240×320 MCUFRIEND TFT over USB serial. The Arduino acknowledges each row to keep the transfer synchronized.

## Hardware
- Arduino Uno
- 2.4-inch MCUFRIEND TFT (240×320, reported ID 0x9341)
- USB cable

## Software
- Arduino IDE libraries: `MCUFRIEND_kbv`, `Adafruit GFX Library`
- Python 3
- Python packages: Pillow, pyserial

Install:
```powershell
py -m pip install Pillow pyserial
```

## Data flow
```mermaid
flowchart LR
  I[JPEG photo] --> P[Python: resize + RGB565]
  P -->|USB serial 115200| U[Arduino Uno]
  U -->|row buffer| T[TFT display]
  T --> U
  U -->|K acknowledgement per row| P
```

## Run
1. Put `photo.jpg`, `convert_image.py` and this sketch in the same project folder.
2. Set `PORT` in `convert_image.py` to the Arduino COM port.
3. Upload `tft_image_transfer.ino`.
4. Close Arduino IDE Serial Monitor.
5. Run `py convert_image.py`.

The Python script expects a 240×320 image transfer and waits for the Arduino's `READY` message. The sketch sends one `K` byte after each received row.

**Asset note:** The source Dropbox folder contains `photo.jpg`; the current GitHub text-file publishing connection cannot upload that binary image, so include your own `photo.jpg` beside the script when running it.

**Important:** The TFT shield uses the Uno's parallel display pins; serial communication still uses USB D0/D1. Do not open Serial Monitor while the Python sender owns the COM port.