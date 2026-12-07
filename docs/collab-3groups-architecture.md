# Arsitektur Kolaborasi 3 Kelompok (LM35 + Op-Amp + LPF + Firebase)

## 1. Geometri & Koordinat Grid (cm)
- Jarak antar sensor membentuk segitiga sama sisi dengan panjang sisi `7.0 cm`:
  - **S1 (`VarelAngga`):** `(0.0, 0.0) cm`
  - **S2 (`NafisTasya`):** `(7.0, 0.0) cm`
  - **S3 (`AnggaraDhiaz`):** `(3.5, 6.06) cm`

## 2. Pengkondisian Sinyal & Parameter Default
- **Hardware:** Sensor suhu LM35 + penguat Op-Amp + Low Pass Filter (LPF) sebelum masuk pin ADC ESP32.
- **Kalibrasi ADC:** Menggunakan `analogReadMilliVolts()` dengan kompensasi `OPAMP_GAIN` dan `calibrationOffset`, serta penyaringan lonjakan ekstrem.
- **Parameter default:** Ambang suhu panas `30.0 °C`, interval pengiriman/polling `1000 ms`, dan batas timeout node `8000 ms` (`8 detik`).

## 3. Catatan Keandalan Koneksi
- Pisahkan retry WiFi berkala dari transaksi Firebase, periksa `Firebase.ready()` sebelum membaca/menulis, dan pastikan catu daya/kabel USB ESP32 stabil agar tidak terjadi reset berulang saat koneksi TLS aktif.
