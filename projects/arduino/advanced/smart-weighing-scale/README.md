# Smart Weighing Scale — HX711 + InfluxDB

An Arduino load-cell reader paired with a Python logger. Stable weight samples are collected from the serial stream and written to an InfluxDB 1.x database for dashboards such as Grafana.

## Hardware
- Arduino Uno
- 5 kg load cell and HX711 amplifier
- Raspberry Pi or Windows/Linux computer
- USB cable and stable mechanical platform

## Wiring
| HX711 | Arduino Uno |
|---|---:|
| DT / DOUT | D5 |
| SCK / CLK | D6 |
| VCC / GND | 5V / GND |

The load-cell wires connect to the HX711 terminals according to the load cell's datasheet.

## Software
- Arduino library: `HX711_ADC`
- Python: `pyserial`, `influxdb`
- InfluxDB 1.x and optionally Grafana

Install Python dependencies:
```bash
python -m pip install -r requirements.txt
```

Upload `scale.ino`. Adjust `LoadCell.setCalFactor(376.0)` using a known calibration weight. Then run:
```bash
python scale_logger.py --port COM5 --dry-run
python scale_logger.py --port COM5 --host 127.0.0.1 --database weight
```
On Linux, use a serial port such as `/dev/ttyACM0`. The logger accepts only `W,<grams>` records, waits for a stable sample window, and stores at most one reading per configured interval.

## Verification
The Arduino and Python sources have been reviewed. Calibration, serial-port selection, InfluxDB connectivity, and physical weighing accuracy must be tested on the target hardware.

## Hardware guide

See [Wiring diagrams and hardware test plan](WIRING_AND_TESTING.md) before connecting components.
