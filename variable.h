//variable.h

#include <Adafruit_MLX90614.h>
#include "HX711.h"
#include "math.h"

Adafruit_MLX90614 mlx = Adafruit_MLX90614();

// Pin untuk HX711
const int LoadCellDoutPin = 47;  // Pin Data (DT)
const int LoadCellSckPin = 45;   // Pin Clock (SCK)

float jarak[4];
int counter[4];
char echo[] = { 3, 5, 0, 9 };
char trig[] = { 2, 4, 0, 8 };
int tinggi_badan;
float tinggi;
const float tinggi_tiang = 201;

int reading;
int bmi;
int BM;

// Membuat objek HX711
HX711 scale;