# Hardware Wiring & Test Plan — HX711 Smart Weighing Scale

## Architecture

```mermaid
flowchart LR
  LC["Load cell"] --> HX["HX711 amplifier"]
  HX -->|"DOUT D5 / SCK D6"| UNO["Arduino Uno"]
  UNO -->|"USB serial: W,grams"| PC["Python scale_logger.py"]
  PC --> DB["InfluxDB 1.x"]
  DB --> G["Optional Grafana dashboard"]
```

## Wiring

| HX711 module | Arduino Uno |
|---|---:|
| VCC | 5V (only if supported by the module) |
| GND | GND |
| DT / DOUT | D5 |
| SCK / CLK | D6 |

Connect the load cell's excitation and signal wires to the HX711 E+, E−, A+ and A− terminals according to the load-cell datasheet. Wire colours are not standardized; do not rely on colour alone.

## Mechanical and power notes
- Mount the load cell in the correct orientation and use the intended fixed and loading ends.
- Keep the platform from rubbing against the frame; side loads distort readings.
- Use a stable USB connection and keep load-cell signal wires away from motor and mains wiring.
- The calibration factor in the sketch is only a starting value. Calibrate with a known mass.

## Bring-up checklist
- [ ] Inspect load-cell mounting and verify there is no mechanical binding.
- [ ] Upload the sketch and open Serial Monitor at 9600 baud.
- [ ] Confirm serial lines have the format `W,<number>`.
- [ ] With no load, observe whether the reading is stable near zero; note any offset.
- [ ] Place a known calibration mass and adjust `setCalFactor()` until the reading matches.
- [ ] Remove and reapply the mass several times to check repeatability.
- [ ] Install Python dependencies from `requirements.txt`.
- [ ] Run the logger in `--dry-run` mode and confirm stable readings are reported.
- [ ] Start InfluxDB 1.x, create the configured database, and run without `--dry-run`.
- [ ] Confirm measurements appear in the database before configuring a dashboard.

## Troubleshooting
- Negative or wildly varying readings: check load-cell wiring, mechanical mounting, ground and calibration factor.
- No serial records: check COM port, baud rate and that the Arduino sketch is the version that emits `W,`.
- Python cannot connect to InfluxDB: verify service status, host, port and database.
