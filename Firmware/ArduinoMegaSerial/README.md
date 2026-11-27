# Firmware Arduino Mega — pembaca sensor dan serial

Folder ini berisi source firmware untuk Arduino Mega yang membaca sensor dan mengirim data ke ESP32.

## File

- [`Sisabet.ino`](Sisabet.ino)
- [`tinggi.h`](tinggi.h)
- [`variable.h`](variable.h)

## Perangkat dan library

- Arduino Mega atau board kompatibel dengan Serial1 dan pin yang sama.
- Load cell + HX711 pada pin DOUT `47`, SCK `45`.
- Tiga sensor ultrasonik.
- Sensor temperatur MLX90614.
- Library Adafruit MLX90614 dan HX711.

## Cara install

1. Pasang Arduino IDE serta library Adafruit MLX90614 dan HX711.
2. Simpan ketiga file dalam satu sketch folder.
3. Pilih board dan port Arduino Mega.
4. Periksa pemetaan pin pada `variable.h` dan `tinggi.h`.
5. Compile dan upload `Sisabet.ino`.

## Cara running

- Serial debug: 9600 baud.
- Serial ke ESP32: `Serial1` pada 115200 baud.
- Payload: `tinggi|berat|temperatur` diakhiri newline setiap sekitar 500 ms.
- Hubungkan TX/RX dengan board gateway secara tersilang dan ground bersama.

## Kalibrasi

- Lakukan tare HX711 tanpa beban.
- Kalibrasi HX711 dengan beban standar; sesuaikan `scale.set_scale(...)`.
- Ukur ulang jarak acuan sensor dan sesuaikan `tinggi_tiang`.
- Uji MLX90614 pada permukaan/kondisi yang dapat diperbandingkan.
