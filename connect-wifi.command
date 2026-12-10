#!/bin/bash
python3 - <<'PY'
import getpass
import glob
import os
import select
import termios
import time
import tty

ports = glob.glob('/dev/cu.wchusbserial*') + glob.glob('/dev/cu.usbserial*')
if len(ports) != 1:
    raise SystemExit('Plug in the ESP32 and reopen this setup window.')
name = input('Wi-Fi name: ').encode()
password = getpass.getpass('Wi-Fi password (typing is hidden): ').encode()
if not 1 <= len(name) <= 32 or len(password) > 64 or b'\n' in name + password:
    raise SystemExit('Check the Wi-Fi name and password and try again.')

fd = os.open(ports[0], os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
try:
    tty.setraw(fd)
    settings = termios.tcgetattr(fd)
    settings[4] = settings[5] = termios.B115200
    termios.tcsetattr(fd, termios.TCSANOW, settings)
    os.write(fd, b'w' + name + b'\n' + password + b'\n')
    print('Waiting for a live humidity reading…', flush=True)
    response = b''
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        if select.select([fd], [], [], 0.5)[0]:
            response += os.read(fd, 4096)
            for line in response.split(b'\n')[:-1]:
                if b'LIVE | NYC humidity:' in line:
                    print(line.decode(errors='replace'))
                    raise SystemExit(0)
            response = response.rsplit(b'\n', 1)[-1]
    print('No live reading arrived yet. Check the network and password, then reopen Wi-Fi setup.')
finally:
    os.close(fd)
PY
