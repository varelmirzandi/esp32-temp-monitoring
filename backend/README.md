# ESP32 + LM35 Telemetry Backend

Layanan *backend* Python untuk menyediakan *endpoint* telemetri JSON dan melayani antarmuka *dashboard* web.

## Berkas di Folder Ini
- `server.py` — *Server* Python yang menyediakan *endpoint* JSON di `/api/telemetry` (suhu, tegangan *raw* LM35, tegangan keluaran *op-amp* + LPF, serta status `NORMAL`/`WARNING`/`ALERT`) dan melayani `dashboard/index.html`.

## Cara Menjalankan
- Jalankan *server* dari akar repositori: `python3 backend/server.py`
- Periksa respons *endpoint* telemetri di `/api/telemetry` sesuai *host* dan *port* yang dikonfigurasi pada `server.py`.

## Catatan Keamanan
- Simpan kredensial, URL privat, atau token API di luar repositori atau melalui variabel lingkungan agar tidak terekspos di kode sumber.
