# BRD — Dokumentasi board/layout PCB

Layout board source tersedia di [`SISABET_ESP.brd`](SISABET_ESP.brd).

## Tujuan

File `.brd` digunakan untuk meninjau footprint, penempatan komponen, jalur, layer, pad, clearance, dan kesiapan fabrikasi PCB.

## Pemeriksaan yang diperlukan

1. Pastikan `.brd` berasal dari revisi `.sch` yang sama.
2. Jalankan Design Rule Check (DRC) menggunakan aturan pabrik PCB.
3. Periksa komponen, layer, outline, drill, clearance, dan jalur belum terhubung.
4. Cocokkan posisi konektor dengan mekanik dan kebutuhan firmware.
5. Ekspor Gerber/drill hanya setelah hasil DRC dan pemeriksaan visual selesai.

## Belum tersedia

Aturan fabrikasi, dimensi final, hasil DRC, Gerber, BOM, hasil produksi, dan bukti pengujian PCB belum dicantumkan. File `.brd` belum otomatis berarti siap produksi.
