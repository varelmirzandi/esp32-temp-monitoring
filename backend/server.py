import json
import math
import os
import random
import time
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
DASHBOARD_DIR = REPO_ROOT / "dashboard"

HOST = os.getenv("HOST", "127.0.0.1")
PORT = int(os.getenv("PORT", "8080"))
ALERT_THRESHOLD_C = float(os.getenv("ALERT_THRESHOLD_C", "30.0"))
OPAMP_GAIN = float(os.getenv("OPAMP_GAIN", "2.0"))

START_TIME = time.time()
CURRENT_TEMP = 28.5
SPIKE_TARGET = None
SPIKE_UNTIL = 0.0


class TelemetryHandler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        target_dir = str(DASHBOARD_DIR if DASHBOARD_DIR.exists() else Path.cwd())
        super().__init__(*args, directory=target_dir, **kwargs)

    def _send_json(self, code, payload):
        body = json.dumps(payload).encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_POST(self):
        global CURRENT_TEMP, SPIKE_TARGET, SPIKE_UNTIL
        if self.path.startswith("/api/spike"):
            now = time.time()
            SPIKE_TARGET = min(74.5, max(CURRENT_TEMP + 12.0, ALERT_THRESHOLD_C + 8.0))
            SPIKE_UNTIL = now + 9.0
            CURRENT_TEMP = min(74.5, CURRENT_TEMP + 6.0)
            self._send_json(200, {
                "ok": True,
                "spike_target_c": round(SPIKE_TARGET, 2),
                "current_temp_c": round(CURRENT_TEMP, 2),
                "duration_sec": 9,
            })
            return

        self.send_error(404, "Endpoint not found")

    def do_GET(self):
        global CURRENT_TEMP, SPIKE_TARGET, SPIKE_UNTIL
        if self.path.startswith("/api/telemetry"):
            now = time.time()
            elapsed = now - START_TIME
            wave = math.sin(elapsed / 8.0) * 1.0
            noise = random.uniform(-0.35, 0.35)

            if SPIKE_TARGET is not None and now < SPIKE_UNTIL:
                target = SPIKE_TARGET + random.uniform(-1.0, 1.0)
                CURRENT_TEMP = (CURRENT_TEMP * 0.45) + (target * 0.55)
            else:
                SPIKE_TARGET = None
                baseline = 28.5 + wave + noise
                CURRENT_TEMP = (CURRENT_TEMP * 0.86) + (baseline * 0.14)

            CURRENT_TEMP = max(20.0, min(75.0, CURRENT_TEMP))
            raw_volt = round(CURRENT_TEMP * 0.01, 4)
            filtered_volt = round(raw_volt * OPAMP_GAIN, 4)
            warn_threshold = ALERT_THRESHOLD_C - 2.0
            status = (
                "ALERT"
                if CURRENT_TEMP >= ALERT_THRESHOLD_C
                else ("WARNING" if CURRENT_TEMP >= warn_threshold else "NORMAL")
            )

            self._send_json(200, {
                "timestamp": time.strftime("%Y-%m-%dT%H:%M:%S%z"),
                "uptime_sec": int(elapsed),
                "sensor": f"LM35 + Op-Amp ({OPAMP_GAIN:.1f}x) + LPF",
                "temperature_c": round(CURRENT_TEMP, 2),
                "raw_voltage_v": raw_volt,
                "filtered_voltage_v": filtered_volt,
                "alert_threshold_c": ALERT_THRESHOLD_C,
                "status": status,
            })
            return

        return super().do_GET()

    def log_message(self, format, *args):
        pass


if __name__ == "__main__":
    server = ThreadingHTTPServer((HOST, PORT), TelemetryHandler)
    print(f"IoT backend listening on http://{HOST}:{PORT} (threshold={ALERT_THRESHOLD_C} C)")
    server.serve_forever()
