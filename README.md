# ESP32 Distributed Temperature Monitoring System

Sistem pemantauan suhu terdistribusi berbasis mikrokontroler **ESP32** dan sensor analog **LM35** dengan rangkaian pengondisi sinyal (*op-amp* & *low-pass filter*), terintegrasi ke **Firebase Realtime Database** serta *dashboard* web visualisasi.

## Arsitektur Sistem
1. **Sensor & Pengondisi Sinyal:** Pembacaan tegangan analog LM35 yang diperkuat dan difilter untuk mengurangi *noise* frekuensi tinggi.
2. **Node Mikrokontroler (ESP32):** Akuisisi ADC, kalibrasi suhu, dan pengiriman data berkala melalui Wi-Fi.
3. **Cloud & Visualisasi:** Penyimpanan *real-time* di Firebase dan tampilan grafik/peta spasial berbasis HTML/JavaScript.

## Struktur Direktori
- `firmware/`
  - `lm35_reader.ino` — *Firmware* akuisisi sensor suhu LM35 dan pengiriman telemetri pada ESP32.
  - `README.md` — Catatan *build*, *library*, dan konfigurasi *firmware*.
- `hardware/`
  - `signal-conditioning.md` — Rancangan pengondisi sinyal (*op-amp* & *low-pass filter*) untuk LM35.
  - `README.md` — Ringkasan perangkat keras dan catatan kalibrasi.
- `backend/`
  - `server.py` — Layanan *backend* Python untuk pemrosesan/API telemetri.
  - `README.md` — Panduan menjalankan *backend* dan konfigurasi *endpoint*.
- `dashboard/`
  - `index.html` — Antarmuka web visualisasi data suhu/telemetri.
  - `README.md` — Catatan penggunaan dan integrasi *dashboard*.

## Panduan Penggunaan Singkat
- **Hardware & Firmware:** Tinjau skema pengondisi sinyal di `hardware/signal-conditioning.md` sebelum membuka dan mengunggah `firmware/lm35_reader.ino` melalui Arduino IDE.
- **Backend Python:** Jalankan `python3 backend/server.py` setelah menyesuaikan variabel lingkungan atau konfigurasi *endpoint* yang dibutuhkan.
- **Dashboard Web:** Buka `dashboard/index.html` melalui server lokal atau *reverse proxy* yang mengarah ke sumber data telemetri.

## Catatan Keamanan & Pemeliharaan
- Jangan menyimpan kredensial Wi-Fi, *database secret*/URL privat, atau token API secara langsung di berkas publik; pastikan berkas sensitif tercakup dalam `.gitignore`.
- Sesuaikan pin ADC, faktor kalibrasi, serta alamat *host*/*port* sesuai spesifikasi perangkat keras dan lingkungan lab masing-masing.
