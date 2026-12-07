# ESP32 Distributed Temperature & Hotspot Monitoring System

Sistem pemantauan suhu terdistribusi berbasis mikrokontroler **ESP32** dan sensor analog **LM35** dengan rangkaian pengondisi sinyal (*op-amp* & *low-pass filter*), terintegrasi ke **Firebase Realtime Database** serta *dashboard* web visualisasi (*grafik real-time* & *mapping* grid cm).

## Highlights & Fitur Utama
- **Pengondisian Sinyal & Kalibrasi:** Kompensasi *gain* *op-amp*, penyaringan *noise* (*hardware* LPF + *sampling* & *spike filtering*), serta kalibrasi `analogReadMilliVolts()`.
- **Kolaborasi Multi-Node & Mapping Grid cm:** Mendukung kolaborasi 3 node/kelompok pada grid segitiga sama sisi (`7.0 cm`) dengan pemetaan estimasi titik panas, status `ONLINE` / `OFFLINE`, ambang suhu `30.0 °C`, interval `1000 ms`, dan batas *timeout* `8 detik`.
- **Contoh Konfigurasi Aman:** Menyediakan template konfigurasi tanpa menyimpan kredensial asli.

## Struktur Direktori
- `firmware/`
  - `lm35_reader.ino` — *Firmware* dasar pembacaan suhu LM35 dan pengiriman telemetri.
  - `collab_3groups_lm35_firebase.ino` — *Firmware* kolaborasi 3 node/kelompok dengan sinkronisasi Firebase.
- `dashboard/`
  - `index.html` — *Dashboard* pemantauan telemetri dasar.
  - `collab-3groups-dark.html` — *Dashboard* tema gelap dengan grafik *real-time*, *mapping* grid cm, dan status `ONLINE`/`OFFLINE`.
- `hardware/` — Catatan pengondisi sinyal (*op-amp* & *low-pass filter*) serta kalibrasi.
- `backend/` — Layanan *backend* Python (`server.py`) dan `.env.example`.
- `config/` — Contoh konfigurasi telemetri (`telemetry.example.json`).
- `docs/` — Dokumentasi arsitektur kolaborasi 3 kelompok (`collab-3groups-architecture.md`).
