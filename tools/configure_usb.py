"""Send a ManagedLED profile over USB. Requires Python 3 and pyserial."""
import argparse
import getpass
import json
import time

import serial


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port", help="Serial port shown in Arduino IDE")
    args = parser.parse_args()
    profile = {
        "modemSsid": input("2.4 GHz Wi-Fi name: "),
        "modemPass": getpass.getpass("Wi-Fi password (empty for open Wi-Fi): "),
        "mqttBroker": input("Broker hostname: ").strip(),
        "projectCode": input("Registered project code: ").strip(),
        "mqttUser": input("Device MQTT username: ").strip(),
        "mqttPass": getpass.getpass("Device MQTT password: "),
        "clientId": input("Device MQTT client ID: ").strip(),
    }
    payload = json.dumps(profile, ensure_ascii=False, separators=(",", ":")).encode("utf-8")
    if len(payload) > 1023:
        parser.exit(1, "Profile exceeds the sketch's serial line limit.\n")
    with serial.Serial(args.port, 115200, timeout=0.5) as port:
        time.sleep(2)  # Some USB adapters reset the board when opened.
        port.reset_input_buffer()
        for i in range(0, len(payload), 24):
            port.write(payload[i:i + 24])
            time.sleep(0.01)
        port.write(b"\n")
        deadline = time.monotonic() + 15
        while time.monotonic() < deadline:
            line = port.read_until(size=160).strip()
            if line == b"USB profile saved":
                print("Profile saved. Check MQTT ready in Serial Monitor.")
                return
            if line == b"USB profile rejected" or line == b"Input too long":
                parser.exit(1, "Board rejected the profile. Check the fields and device identity.\n")
    parser.exit(1, "No confirmation. Check the port, baud rate and uploaded sketch.\n")


if __name__ == "__main__":
    main()
