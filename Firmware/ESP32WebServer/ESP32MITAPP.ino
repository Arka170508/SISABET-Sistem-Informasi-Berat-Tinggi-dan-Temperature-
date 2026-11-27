#include <WiFiManager.h>
#include <WebServer.h>

WebServer server(80);
WiFiManager wm;

#define RX_PIN 16
#define TX_PIN 17
#define LED 15
#define BUZZER 4

String receivedData = "";

void ResetSettings() {
  wm.resetSettings();
  delay(2000);
  ESP.restart();
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);
  pinMode(2, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);
  digitalWrite(LED, LOW);

  bool res = wm.autoConnect("SISABET", "SISABET12345");

  if (!res) {
    Serial.println("failed to connect and hit timeout");
    delay(3000);
    ResetSettings();
  } else {
    tone(BUZZER, 2100, 200);
    delay(200);
    tone(BUZZER, 3100, 200);
    delay(200);
    tone(BUZZER, 3999, 500);
    delay(700);
    digitalWrite(LED, HIGH);

    Serial.println("");
    Serial.print("WiFi connected To: ");
    Serial.println(WiFi.SSID());
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
  }

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  if (Serial2.available()) {
    receivedData = Serial2.readStringUntil('\n');
    Serial.println("Data received: " + receivedData);
  }
  server.handleClient();
  delay(500);
}

void handleRoot() {
  server.send(200, "text/plain", receivedData);
}
