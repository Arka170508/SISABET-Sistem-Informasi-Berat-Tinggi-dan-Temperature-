void baca_tinggi() {
  const int numReadings = 5;  // Number of readings to average for each sensor
  int n, i;
  int totalCounter[4] = {0, 0, 0, 0};  // Accumulate counts for each sensor

  // Take multiple readings for each sensor and average them
  for (n = 1; n <= 3; n++) {
    counter[n] = 0;  // Reset the counter for each reading cycle
    totalCounter[n] = 0;  // Reset the accumulator for averaging

    for (i = 0; i < numReadings; i++) {
      // Trigger the ultrasonic pulse
      digitalWrite(trig[n], HIGH);
      delayMicroseconds(20);
      digitalWrite(trig[n], LOW);

      // Measure the duration of the echo
      while (digitalRead(echo[n]) == LOW) {}  // Wait for echo to go HIGH
      counter[n] = 0;  // Reset counter before measuring
      while (digitalRead(echo[n]) == HIGH) {
        counter[n]++;
        if (counter[n] > 1500) break;  // Prevent overflow
      }

      totalCounter[n] += counter[n];  // Accumulate the counter value
      delay(10);  // Small delay between readings to stabilize sensor
    }

    // Calculate the average distance for each sensor
    jarak[n] = (totalCounter[n] / numReadings) / 7.5;  // Convert counter to distance in cm
  }

  // Determine the minimum distance among sensors
  if      (jarak[1] < jarak[2] && jarak[1] < jarak[3]) {
    tinggi = jarak[1];
  }
  else if (jarak[2] < jarak[1] && jarak[2] < jarak[3]) {
    tinggi = jarak[2];
  }
  else if (jarak[3] < jarak[1] && jarak[3] < jarak[2]) {
    tinggi = jarak[3];
  }

  tinggi_badan = tinggi_tiang - tinggi;  // Calculate actual height based on reference
  // Serial.println(tinggi_badan);  // Uncomment to debug height measurement
}