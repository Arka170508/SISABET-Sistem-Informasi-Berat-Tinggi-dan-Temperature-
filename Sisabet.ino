#include "variable.h"
#include "tinggi.h"

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial1.begin(115200);

  pinMode(trig[1], OUTPUT);
  pinMode(echo[1], INPUT_PULLUP);
  pinMode(trig[2], OUTPUT);
  pinMode(echo[2], INPUT_PULLUP);
  pinMode(trig[3], OUTPUT);
  pinMode(echo[3], INPUT_PULLUP);

  while (!Serial)
    ;
  if (!mlx.begin()) {
    Serial.println("Error connecting to MLX sensor. Check wiring.");
    while (1)

      ;
  };

  scale.begin(LoadCellDoutPin, LoadCellSckPin);
  scale.set_scale(-24200);  // Tentukan nilai kalibrasi yang sesuai untuk sensor kamu (untuk \\1kg).
  scale.tare();

  Serial.println("TIMBANGAN SIAP DIGUNAKAN");
}

void loop() {
  // put your main code here, to run repeatedly:
  baca_tinggi();
  reading = scale.get_units(10);  // Mengambil rata-rata pembacaan dari 10 kali sampel
  String data = String(tinggi_badan) + "|" + String(reading) + "|" + String(mlx.readObjectTempC());
  Serial.println(data);
  Serial1.println(data);
  delay(500);
}