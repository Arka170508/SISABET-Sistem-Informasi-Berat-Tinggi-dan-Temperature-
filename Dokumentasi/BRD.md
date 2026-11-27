# BISNIS REQUIREMENTS DOCUMENT (BRD)

Dokumen ini adalah BRD untuk kebutuhan bisnis dan ruang lingkup SISABET. Berbeda dengan `Hardware/BRD.md`, yang mendokumentasikan layout board PCB.

## Tujuan

SISABET bertujuan menjadi prototipe embedded/IoT yang mengakuisisi berat, tinggi, dan temperatur objek, lalu menyampaikannya ke aplikasi.

## Pemangku kepentingan

- Pengembang/perakit
- Operator uji
- Pemelihara firmware/aplikasi
- Reviewer portofolio

## Ruang lingkup

Termasuk:

- Akuisisi tiga jarak ultrasonik.
- Akuisisi berat melalui HX711/load cell.
- Akuisisi temperatur objek melalui MLX90614.
- Pengiriman payload serial dari Arduino Mega.
- Gateway HTTP pada ESP32.
- APK Android dan solution desktop yang tersedia.
- Skematik dan board layout EAGLE.

Belum dikonfirmasi:

- Akurasi terukur dan repeatability.
- Sertifikasi keselamatan/medis.
- Autentikasi dan keamanan end-to-end.
- Source aplikasi Android/desktop lengkap.
- Validasi lingkungan produksi.

## Kebutuhan fungsional

| ID | Kebutuhan | Status |
|---|---|---|
| FR-01 | Membaca tiga jarak ultrasonik | Ada di firmware |
| FR-02 | Membaca berat melalui load cell/HX711 | Ada di firmware; kalibrasi diperlukan |
| FR-03 | Membaca temperatur objek MLX90614 | Ada di firmware |
| FR-04 | Mengirim payload tinggi|berat|temperatur | Ada di firmware |
| FR-05 | ESP32 menyajikan data terakhir melalui HTTP | Ada di firmware |
| FR-06 | Menampilkan data pada aplikasi | APK/solution ada; perlu verifikasi source dan end-to-end |

## Batasan

- Nilai kalibrasi, pin, board, dan mekanik harus diverifikasi terhadap perangkat fisik.
- Bukan alat medis atau alat diagnosis tersertifikasi.
- HTTP ESP32 tidak terenkripsi dan tidak memiliki autentikasi.
- Klain performa harus disertai metode dan hasil pengujian aktual.
