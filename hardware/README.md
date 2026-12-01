# Analog Signal Conditioning & Sensor Notes

Catatan rangkaian pengondisi sinyal dan karakteristik pembacaan untuk sensor suhu analog **LM35** (`10 mV/°C`).

## Berkas di Folder Ini
- `signal-conditioning.md` — Rancangan pengondisi sinyal (*op-amp* & *low-pass filter*) untuk LM35.

## Cakupan Topik
- Penguatan sinyal menggunakan *op-amp* (termasuk skenario *gain* seperti `2.0x` sesuai rancangan).
- Penyaringan *noise* frekuensi tinggi menggunakan *low-pass filter* sebelum masuk ke ADC.
- Catatan kalibrasi, batas tegangan keluaran, dan pengecekan kestabilan pembacaan.
