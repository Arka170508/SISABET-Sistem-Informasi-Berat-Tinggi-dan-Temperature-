# SISABET — Sistem Informasi Berat, Tinggi, dan Temperatur

SISABET adalah prototipe sistem embedded untuk membaca berat, tinggi, dan temperatur objek, kemudian menampilkan atau mengirim hasil melalui serial dan Wi-Fi.

> Status: prototipe edukasi. Belum tervalidasi sebagai alat medis atau klaim akurasi klinis.

## Ringkasan fungsi

- Arduino Mega membaca tiga sensor ultrasonik untuk estimasi tinggi.
- Load cell dan HX711 membaca berat; perlu tare serta kalibrasi beban.
- MLX90614 membaca temperatur objek.
- Arduino Mega mengirim data serial dengan format `tinggi|berat|temperatur`.
- ESP32 menerima serial, terhubung ke Wi-Fi, dan menyajikan data terakhir melalui HTTP.
- APK Android dan project desktop tersedia sebagai artefak pendukung, dengan status kelengkapan yang dicatat secara terbuka.

## Struktur repository

```text
.
├── Hardware/
│   ├── README.md
│   ├── SCH.md
│   ├── BRD.md
│   ├── SISABET_ESP.sch
│   └── SISABET_ESP.brd
├── Firmware/
│   ├── ArduinoMegaSerial/
│   │   ├── README.md
│   │   ├── Sisabet.ino
│   │   ├── tinggi.h
│   │   └── variable.h
│   └── ESP32WebServer/
│       ├── README.md
│       └── ESP32MITAPP.ino
├── Aplikasi-Android/
├── Aplikasi-Desktop/
├── Dokumentasi/
│   └── BRD.md
├── sisabet.apk
├── Serial.sln
└── LICENSE
```

## Perangkat keras

Dokumentasi hardware dipisahkan berdasarkan tujuan:

- [`Hardware/SCH.md`](Hardware/SCH.md) — skematik rangkaian.
- [`Hardware/BRD.md`](Hardware/BRD.md) — layout/board PCB.
- [`Hardware/`](Hardware/) — berkas EAGLE asli `.sch` dan `.brd`.
- [`Dokumentasi/BRD.md`](Dokumentasi/BRD.md) — Business Requirements Document.

Jangan memakai `.brd` sebagai singkatan BRD secara global; pada folder `Hardware`, `.brd` adalah file board/layout Autodesk EAGLE.

## Firmware

### Arduino Mega — pembaca sensor dan serial

Lokasi: [`Firmware/ArduinoMegaSerial/`](Firmware/ArduinoMegaSerial/)

Firmware utama membaca tiga sensor ultrasonik, HX711/load cell, dan MLX90614, lalu mengirim payload ke `Serial1` pada 115200 baud. Serial Monitor menggunakan 9600 baud.

Library yang dipakai:

- Adafruit MLX90614
- HX711

Catatan penting:

- Nilai `tinggi_tiang` pada source adalah `201 cm` dan harus disesuaikan berdasarkan pengukuran tiang aktual.
- Faktor kalibrasi HX711 awal adalah `-24200`; lakukan tare dan kalibrasi ulang dengan beban acuan.
- Pin HX711 source: DOUT `47`, SCK `45`; cek kecocokannya dengan board aktual.

### ESP32 — Wi-Fi dan web server

Lokasi: [`Firmware/ESP32WebServer/`](Firmware/ESP32WebServer/)

ESP32 menerima payload melalui `Serial2` pada RX GPIO `16`, TX GPIO `17`, dan 115200 baud, lalu menyajikannya pada endpoint HTTP `/` port `80`.

Library yang dipakai:

- WiFiManager
- WebServer

Portal konfigurasi Wi-Fi memakai nama `SISABET`. Web server tidak mengenkripsi atau mengautentikasi data; gunakan hanya pada jaringan tepercaya.

## Format data

```text
tinggi|berat|temperatur
```

Nilai dipisahkan oleh karakter `|` dan diakhiri newline. Unit serta status error harus dicocokkan dengan implementasi aplikasi; dokumentasi ini belum menggantikan validasi end-to-end.

## Aplikasi Android

APK tersedia di [`sisabet.apk`](sisabet.apk).

Untuk instalasi dan keterbatasan informasi, lihat [`Aplikasi-Android/README.md`](Aplikasi-Android/README.md). Source MIT App Inventor `.aia`, versi Android minimum, izin, dan dokumentasi layar belum tersedia di repository.

## Aplikasi desktop

Solution Visual Studio tersedia di [`Serial.sln`](Serial.sln). Source `Serial.csproj` tidak terlihat dalam susunan repository saat ini, dan tidak ada EXE/installer yang dapat diverifikasi.

Lihat [`Aplikasi-Desktop/README.md`](Aplikasi-Desktop/README.md) sebelum build atau distribusi.

## Instalasi firmware

1. Buka folder firmware Arduino Mega di Arduino IDE dan pasang library MLX90614 serta HX711.
2. Pastikan `Sisabet.ino`, `tinggi.h`, dan `variable.h` berada dalam satu sketch folder.
3. Cocokkan pin, board, catu daya, dan level logika dengan wiring aktual.
4. Kalibrasi ultrasonik, load cell, dan MLX90614 dengan alat acuan.
5. Upload firmware Arduino Mega.
6. Pasang library WiFiManager pada environment ESP32, buka dan upload firmware ESP32.
7. Hubungkan TX/RX board secara tersilang dan pastikan ground bersama.

## Cara menjalankan

1. Nyalakan Arduino Mega dan ESP32 melalui sumber daya yang sesuai.
2. Selesaikan konfigurasi Wi-Fi pada ESP32 melalui portal `SISABET` jika dibutuhkan.
3. Buka Serial Monitor ESP32 pada 115200 untuk melihat IP.
4. Dari perangkat pada jaringan yang sama, buka `http://<IP-ESP32>/`.
5. Pastikan payload serial diterima dan ditampilkan dengan format/unit yang benar.

## Spesifikasi/parameter dalam source

| Bagian | Nilai/parameter |
|---|---|
| Tinggi tiang acuan | 201 cm |
| Jumlah rata-rata sensor tinggi | 5 pembacaan |
| Pin ultrasonik | Sesuai `variable.h` |
| Pin HX711 | DOUT 47, SCK 45 |
| Kalibrasi HX711 awal | -24200 |
| Baud Serial debug Arduino | 9600 |
| Baud Serial1 Arduino ke ESP32 | 115200 |
| UART ESP32 | RX 16, TX 17, 115200 |
| Web server ESP32 | HTTP port 80 |

Nilai di atas berasal dari source saat ini. Validasi fisik dan pengujian akurasi masih diperlukan.

## Portofolio LinkedIn

Tampilkan SISABET sebagai proyek prototipe embedded/IoT yang mengintegrasikan sensor, firmware, web server, dan aplikasi. Cantumkan hasil pengujian aktual, foto, diagram wiring terverifikasi, tangkapan layar, dan video demonstrasi. Hindari klaim medis atau akurasi yang belum dibuktikan.

## Lisensi

Lihat [`LICENSE`](LICENSE).
