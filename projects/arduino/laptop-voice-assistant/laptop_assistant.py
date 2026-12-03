"""
Laptop voice companion for the Arduino Uno assistant.

Requirements:
    py -3.15 -m pip install pyserial

Run:
    1. Close Arduino Serial Monitor.
    2. Set PORT below (example: "COM5").
    3. Run: py -3.15 laptop_assistant.py

Speech uses Windows' built-in System.Speech via Windows PowerShell 5.1.
If Microsoft Zira is installed, the script prefers it; otherwise Windows'
default installed speech voice is used.

The laptop's current default audio output is used. Pair a Bluetooth speaker
in Windows and select it as the output device before launching this script.
"""

import base64
import queue
import subprocess
import threading
import time

import serial
import serial.tools.list_ports

PORT = "COM5"       # CHANGE THIS to your Arduino COM port
BAUD = 115200

speech_queue = queue.Queue()
stop_event = threading.Event()

EVENTS = {
    "BOOT": (
        "Hello! I am online. My sensors are ready. Let's get started.",
        "natural",
    ),
    "IR": (
        "Motion detected nearby.",
        "robotic",
    ),
    "NEAR": (
        "An object is approaching. Please be careful.",
        "robotic",
    ),
    "DARK": (
        "It is getting dark. Night awareness is active.",
        "natural",
    ),
    "IDLE": (
        "Area clear. I am watching.",
        "natural",
    ),
}


def make_ssml(text: str, style: str) -> str:
    """Create SSML with a subtle natural or robotic delivery."""
    # XML escape user-facing text so punctuation cannot break the SSML.
    import html
    safe_text = html.escape(text)

    if style == "robotic":
        # A slightly lower pitch and brisker rate create a restrained synthetic feel.
        prosody = '<prosody rate="+8%" pitch="-12%">'
    else:
        prosody = '<prosody rate="0%" pitch="0%">'

    return (
        '<?xml version="1.0"?>'
        '<speak version="1.0" '
        'xmlns="http://www.w3.org/2001/10/synthesis" xml:lang="en-US">'
        + prosody + safe_text + '</prosody></speak>'
    )


def speak_windows(text: str, style: str = "natural") -> None:
    """Speak through the current Windows default audio output."""
    ssml = make_ssml(text, style)
    encoded = base64.b64encode(ssml.encode("utf-8")).decode("ascii")

    # Use Windows PowerShell 5.1 and the built-in .NET System.Speech engine.
    ps_script = (
        "$ErrorActionPreference='Stop'; "
        "Add-Type -AssemblyName System.Speech; "
        "$s=New-Object System.Speech.Synthesis.SpeechSynthesizer; "
        "$v=$s.GetInstalledVoices() | "
        "Where-Object { $_.VoiceInfo.Name -like '*Zira*' } | "
        "Select-Object -First 1; "
        "if($v){$s.SelectVoice($v.VoiceInfo.Name)}; "
        f"$x=[Text.Encoding]::UTF8.GetString("
        f"[Convert]::FromBase64String('{encoded}')); "
        "$s.SpeakSsml($x); "
        "$s.Dispose()"
    )

    creation_flags = getattr(subprocess, "CREATE_NO_WINDOW", 0)
    result = subprocess.run(
        [
            "powershell.exe",
            "-NoLogo",
            "-NoProfile",
            "-NonInteractive",
            "-Command",
            ps_script,
        ],
        capture_output=True,
        text=True,
        timeout=35,
        creationflags=creation_flags,
    )

    if result.returncode != 0:
        details = (result.stderr or result.stdout or "Unknown PowerShell error").strip()
        raise RuntimeError(details)


def speech_worker():
    while not stop_event.is_set():
        try:
            item = speech_queue.get(timeout=0.25)
        except queue.Empty:
            continue

        if item is None:
            speech_queue.task_done()
            break

        text, style = item
        try:
            print(f"[VOICE/{style}] {text}")
            speak_windows(text, style)
        except Exception as exc:
            print("[TTS ERROR]", exc)
            print("Check that Windows PowerShell 5.1 and a Windows speech voice are available.")
        finally:
            speech_queue.task_done()


def list_ports():
    ports = list(serial.tools.list_ports.comports())
    print("\nAvailable serial ports:")
    if not ports:
        print("  No serial ports found. Connect the Uno and check its USB cable/driver.")
    for p in ports:
        print(f"  {p.device}: {p.description}")


def main():
    list_ports()
    print(f"\nConnecting to {PORT} at {BAUD} baud...")
    print("Close Arduino IDE Serial Monitor before running this program.")

    worker = threading.Thread(target=speech_worker, daemon=True)
    worker.start()

    try:
        with serial.Serial(PORT, BAUD, timeout=1) as board:
            # Opening Uno's serial port usually resets the board.
            print("Connected. Waiting for the Arduino to reboot...")
            time.sleep(2.5)
            print("Listening for Arduino events. Press Ctrl+C to stop.\n")

            while True:
                raw = board.readline()
                if not raw:
                    continue

                line = raw.decode("utf-8", errors="replace").strip()
                if not line:
                    continue

                print("[ARDUINO]", line)

                if not line.startswith("EVT:"):
                    continue

                event = line[4:].strip().upper()
                action = EVENTS.get(event)
                if action:
                    speech_queue.put(action)

    except serial.SerialException as exc:
        print("\nSERIAL CONNECTION ERROR:", exc)
        print("Check PORT, USB cable, Arduino driver, and close Serial Monitor.")
    except KeyboardInterrupt:
        print("\nStopping assistant...")
    finally:
        stop_event.set()
        speech_queue.put(None)
        worker.join(timeout=2)


if __name__ == "__main__":
    main()

