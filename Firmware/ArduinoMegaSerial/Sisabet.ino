#include "variable.h"
#include "tinggi.h"

void setup() {
  Serial.begin(9600);
  Serial1.begin(115200);

  pinMode(trig[1], OUTPUT);
  pinMode(echo[1], INPUT_PULLUP);
  pinMode(trig[2], OUTPUT);
  pinMode(echo[2], INPUT_PULLUP);
  pinMode(trig[3], OUTPUT);
  pinMode(echo[3], INPUT_PULLUP);

  while (!Serial);

  if (!mlx.begin()) {
    Serial.println("Error connecting to MLX sensor. Check wiring.");
    while (1);
  }

  scale.begin(LoadCellDoutPin, LoadCellSckPin);
  scale.set_scale(-24200);
  scale.tare();

  Serial.println("TIMBANGAN SIAP DIGUNAKAN");
}

void loop() {
  baca_tinggi();
  reading = scale.get_units(10);
  String data = String(tinggi_badan) + "|" + String(reading) + "|" + String(mlx.readObjectTempC());
  Serial.println(data);
  Serial1.println(data);
  delay(500);
}
