#!/usr/bin/env python3
"""Send a password to an explicitly opened FlipperPass USB input screen."""
import argparse
import sys
from getpass import getpass

import serial
from serial.tools import list_ports


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("port", nargs="?", help="The second Flipper USB serial port")
    parser.add_argument("--list", action="store_true", help="List USB serial ports")
    args = parser.parse_args()
    if args.list:
        for port in list_ports.comports():
            print(port.device, port.description)
        return
    if not args.port:
        parser.error("Specify a serial port or use --list.")

    if not sys.stdin.isatty():
        parser.error("Run from an interactive terminal so password input stays hidden.")

    with serial.Serial(args.port, 115200, timeout=3, write_timeout=3) as connection:
        connection.reset_input_buffer()
        connection.write(b"?\n")
        if connection.readline(64) != b"FlipperPass input v1\n":
            raise SystemExit("No FlipperPass USB input response. Check the port and device screen.")
        try:
            password = getpass("Password (hidden): ").encode("ascii")
        except UnicodeEncodeError:
            raise SystemExit("Use printable ASCII characters.") from None
        if not 1 <= len(password) <= 64 or any(byte < 32 or byte > 126 for byte in password):
            raise SystemExit("The password must contain 1–64 printable ASCII characters.")
        connection.write(password + b"\n")
        connection.flush()
    print("On the Flipper, select OK Use, then Done when ready.")


if __name__ == "__main__":
    main()
