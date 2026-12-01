# ESP32 + LM35 Telemetry Dashboard

Antarmuka simulasi pemantauan suhu *real-time* berbasis HTML/SVG untuk sensor **LM35** (`10 mV/°C`) dengan pengondisi sinyal (*op-amp* dengan *gain* `2.0x` dan *low-pass filter*) serta kontrol ambang batas peringatan.

## Berkas di Folder Ini
- `index.html` — Halaman antarmuka visualisasi suhu, sinyal, dan kontrol ambang batas peringatan.

## Cara Menjalankan
- **Mode *server* lokal terintegrasi:** Jalankan `python3 backend/server.py` dari akar repositori untuk mengakses antarmuka bersama *endpoint* `/api/telemetry`.
- **Mode *static server* saja:** `python3 -m http.server 8080 --bind 127.0.0.1 --directory dashboard`
