"""Receive readings from the trainer kit's "DHT11 + TCP" demo.

Prints each reading and appends it to readings.csv.
Usage: python tcp_server.py [port]
"""
import csv
import re
import socketserver
import sys
from datetime import datetime

READING = re.compile(r"T=(-?\d+\.\d),H=(\d+\.\d)")


class Handler(socketserver.StreamRequestHandler):
    timeout = 5

    def handle(self):
        try:
            line = self.rfile.readline(64).decode("ascii", "replace").strip()
        except OSError:
            return
        match = READING.fullmatch(line)
        if not match:
            print(f"Ignored from {self.client_address[0]}: {line!r}", flush=True)
            return
        now = datetime.now().isoformat(timespec="seconds")
        temperature, humidity = match.groups()
        print(f"{now}  {temperature} C  {humidity} %", flush=True)
        with open("readings.csv", "a", newline="") as f:
            csv.writer(f).writerow([now, temperature, humidity])


if __name__ == "__main__":
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 9000
    with socketserver.TCPServer(("", port), Handler) as server:
        print(f"Listening on port {port}. Press Ctrl+C to stop.", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
