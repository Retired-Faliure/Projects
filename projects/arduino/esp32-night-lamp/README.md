# ESP32 Automatic Night Lamp

Reads an LDR voltage on ESP32 GPIO34 and switches an LED on GPIO2 when the ADC reading falls below a configurable threshold.

## Hardware
- ESP32 DevKit V1 / ESP-WROOM-32
- LDR and 10kΩ resistor (voltage divider), or LDR module with analog output
- LED with 220–330Ω series resistor (if using an external LED)

## Wiring (bare LDR divider)
- 3.3V → LDR → GPIO34
- GPIO34 → 10kΩ resistor → GND
- LED anode → GPIO2 through 220–330Ω; LED cathode → GND

```mermaid
flowchart LR
 L[LDR voltage divider] -->|ADC GPIO34| E[ESP32]
 E -->|GPIO2| D[LED]
 E --> S[Serial Monitor 115200]
```

## Upload
Select the correct ESP32 board and port in Arduino IDE. Upload `esp32_night_lamp.ino`; open Serial Monitor at 115200 baud. Adjust `DARK_THRESHOLD` after observing readings in your room.

**Electrical note:** ESP32 GPIOs are 3.3V only. Never apply 5V to GPIO34. GPIO34 is input-only, suitable for analog sensing. Use a transistor/driver for a larger lamp or load; never connect mains voltage to the ESP32.