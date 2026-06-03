#include <WiFiManager.h>
#include <WebServer.h>

WebServer server(80);  // Membuat web server di port 80
WiFiManager wm;

#define RX_PIN 16  // Pin RX di ESP32 (tergantung koneksi Anda)
#define TX_PIN 17  // Pin TX di ESP32
#define LED 15
#define BUZZER 4

String receivedData = "";  // Variabel untuk menyimpan data dari Arduino Mega

void ResetSettings() {
  wm.resetSettings();
  delay(2000);
  ESP.restart();
}

void setup() {
  // Inisialisasi serial untuk komunikasi ke komputer (Serial Monitor)
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);
  pinMode(2, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);
  digitalWrite(LED, LOW);

  // Menunggu koneksi WiFi
  bool res = wm.autoConnect("SISABET", "SISABET12345");
  if (!res) {
    Serial.println("failed to connect and hit timeout");
    delay(3000);
    ResetSettings();
    delay(5000);
  } else {
    tone(BUZZER, 2100, 200);
    delay(200);
    tone(BUZZER, 3100, 200);
    delay(200);
    tone(BUZZER, 3999, 500);
    delay(700);
    digitalWrite(LED, 1);

    Serial.println("");
    Serial.print("WiFi connected To: ");
    Serial.println(WiFi.SSID());
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
  }
  // Menyiapkan server
  server.on("/", handleRoot);
  server.begin();
  // Inisialisasi serial kedua untuk menerima data dari Arduino Mega
}

void loop() {
  // Cek apakah ada data yang masuk dari Arduino Mega
  if (Serial2.available()) {
    receivedData = Serial2.readStringUntil('\n');
    Serial.println("Data received: " + receivedData);
  }
  // Menjalankan web server
  server.handleClient();
  delay(500);
}

// Fungsi untuk menangani permintaan ke root
void handleRoot() {
  server.send(200, "text/plain", receivedData);
}
