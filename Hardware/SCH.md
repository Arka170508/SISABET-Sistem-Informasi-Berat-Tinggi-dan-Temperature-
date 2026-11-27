# SCH — Dokumentasi skematik

Skematik source tersedia di [`SISABET_ESP.sch`](SISABET_ESP.sch).

## Tujuan

File `.sch` digunakan untuk meninjau simbol komponen, koneksi listrik, net, dan interaksi antarblok sebelum layout atau perakitan.

## Pemeriksaan yang diperlukan

- Buka berkas dengan Autodesk EAGLE yang kompatibel.
- Cocokkan nama net, pin, board, dan konektor dengan firmware aktual.
- Verifikasi level logika dan tegangan UART antara Arduino Mega dan ESP32.
- Verifikasi polaritas, ground, footprint, dan catu daya sensor/modul.
- Jalankan Electrical Rule Check (ERC) dan dokumentasikan hasilnya.

## Informasi yang belum tersedia

BOM lengkap, nomor part, tegangan suplai, rating komponen, hasil ERC, revisi, serta gambar wiring terverifikasi belum tersedia di repository.
