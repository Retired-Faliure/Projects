#!/usr/bin/env python3
"""Read stable HX711 weight samples from an Arduino and store them in InfluxDB 1.x."""

from __future__ import annotations

import argparse
import logging
import statistics
import time
from typing import Optional

import serial
from influxdb import InfluxDBClient


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True, help="Serial port, e.g. COM5 or /dev/ttyACM0")
    parser.add_argument("--baud", type=int, default=9600)
    parser.add_argument("--host", default="localhost")
    parser.add_argument("--influx-port", type=int, default=8086)
    parser.add_argument("--database", default="weight")
    parser.add_argument("--samples", type=int, default=5)
    parser.add_argument("--tolerance", type=float, default=1.0, help="Maximum population standard deviation in grams")
    parser.add_argument("--interval", type=int, default=86400, help="Minimum seconds between stored readings")
    parser.add_argument("--location", default="home")
    parser.add_argument("--dry-run", action="store_true", help="Print stable readings without writing to InfluxDB")
    return parser.parse_args()


def parse_weight(line: bytes) -> Optional[float]:
    try:
        text = line.decode("ascii", errors="strict").strip()
        prefix, value = text.split(",", 1)
        if prefix != "W":
            return None
        weight = float(value)
        return weight if weight >= 0 else None
    except (UnicodeDecodeError, ValueError):
        return None


def main() -> None:
    args = parse_args()
    if args.samples < 2 or args.interval < 0 or args.tolerance < 0:
        raise SystemExit("samples must be >= 2; interval and tolerance must be non-negative")

    logging.basicConfig(
        filename="weight.log",
        level=logging.INFO,
        format="%(asctime)s %(levelname)s %(message)s",
    )

    client = None
    if not args.dry_run:
        client = InfluxDBClient(host=args.host, port=args.influx_port, database=args.database)
        if not client.ping():
            raise SystemExit("InfluxDB is not responding. Check the service and connection settings.")

    readings: list[float] = []
    last_write = 0.0

    try:
        with serial.Serial(args.port, args.baud, timeout=2) as connection:
            time.sleep(2)  # Allow Arduino's serial port to reset after opening.
            print(f"Listening on {args.port} at {args.baud} baud...")
            while True:
                raw = connection.readline()
                weight = parse_weight(raw)
                if weight is None:
                    continue

                readings.append(weight)
                readings = readings[-args.samples:]
                if len(readings) < args.samples:
                    continue

                spread = statistics.pstdev(readings)
                if spread > args.tolerance:
                    continue

                now = time.monotonic()
                if now - last_write < args.interval:
                    continue

                stable_weight = statistics.mean(readings)
                print(f"Stable weight: {stable_weight:.2f} g (spread {spread:.2f} g)")
                if client is not None:
                    payload = [{
                        "measurement": "weight",
                        "tags": {"location": args.location},
                        "fields": {"value_grams": float(stable_weight), "stdev_grams": float(spread)},
                    }]
                    if not client.write_points(payload):
                        raise RuntimeError("InfluxDB rejected the measurement")
                last_write = now
                logging.info("Stored stable weight %.2f g (stdev %.2f g)", stable_weight, spread)
                readings.clear()
    except KeyboardInterrupt:
        print("\nStopped.")
    finally:
        if client is not None:
            client.close()


if __name__ == "__main__":
    main()
