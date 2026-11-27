void baca_tinggi() {
  const int numReadings = 5;
  int n, i;
  int totalCounter[4] = {0, 0, 0, 0};

  for (n = 1; n <= 3; n++) {
    counter[n] = 0;
    totalCounter[n] = 0;

    for (i = 0; i < numReadings; i++) {
      digitalWrite(trig[n], HIGH);
      delayMicroseconds(20);
      digitalWrite(trig[n], LOW);

      while (digitalRead(echo[n]) == LOW);
      counter[n] = 0;

      while (digitalRead(echo[n]) == HIGH) {
        counter[n]++;
        if (counter[n] > 1500) break;
      }

      totalCounter[n] += counter[n];
      delay(10);
    }

    jarak[n] = (totalCounter[n] / numReadings) / 7.5;
  }

  if (jarak[1] < jarak[2] && jarak[1] < jarak[3]) {
    tinggi = jarak[1];
  } else if (jarak[2] < jarak[1] && jarak[2] < jarak[3]) {
    tinggi = jarak[2];
  } else if (jarak[3] < jarak[1] && jarak[3] < jarak[2]) {
    tinggi = jarak[3];
  }

  tinggi_badan = tinggi_tiang - tinggi;
}
