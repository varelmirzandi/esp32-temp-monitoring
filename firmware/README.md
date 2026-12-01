# ESP32 Firmware Notes

Direktori untuk *firmware* akuisisi sensor suhu analog **LM35**, pembacaan ADC pada **ESP32**, kalibrasi nilai, dan pengiriman data telemetri.

## Berkas di Folder Ini
- `lm35_reader.ino` — Kode *firmware* pembacaan sensor suhu LM35 dan pengiriman telemetri.

## Catatan Penggunaan & Keamanan
- Buka `lm35_reader.ino` di Arduino IDE dengan *board package* ESP32 yang sesuai, periksa pin ADC dan parameter kalibrasi, lalu *compile* / *upload* ke perangkat.
- Pastikan berkas berisi kredensial Wi-Fi atau konfigurasi sensitif (`secrets.h`, `firebase_config.json`) tidak di-*commit* ke repositori publik atau sudah tercakup dalam `.gitignore`.
