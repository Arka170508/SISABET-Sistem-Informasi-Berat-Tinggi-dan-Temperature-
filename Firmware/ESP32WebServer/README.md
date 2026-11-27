# Firmware ESP32 — Wi-Fi dan web server

Folder ini berisi source firmware ESP32 sebagai gateway serial dan web server.

## File

- [`ESP32MITAPP.ino`](ESP32MITAPP.ino)

## Konfigurasi

- Serial2 RX: GPIO16
- Serial2 TX: GPIO17
- Baud UART: 115200
- Web server: HTTP port 80
- Endpoint: `/`
- Portal Wi-Fi: `SISABET`

## Library

- WiFiManager
- WebServer melalui core ESP32

## Cara install

1. Pasang board ESP32 dan library WiFiManager di Arduino IDE.
2. Pilih board ESP32 yang sesuai.
3. Buka `ESP32MITAPP.ino` dan upload.

## Cara running

1. Hubungkan ESP32 ke Arduino Mega: TX ke RX lawan, RX ke TX lawan, ground bersama.
2. Pastikan UART menggunakan 115200 baud dan format newline dari source Arduino.
3. Buka Serial Monitor pada 115200.
4. Ikuti proses konfigurasi Wi-Fi jika portal muncul.
5. Catat IP ESP32 lalu buka `http://<IP-ESP32>/` dari perangkat pada jaringan yang sama.

## Keamanan

Endpoint tidak memakai HTTPS atau autentikasi. Gunakan hanya pada jaringan lokal tepercaya dan jangan mem-port-forward atau mengeksposnya ke internet.
