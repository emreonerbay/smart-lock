#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"

const int LED_PIN = 2;
const int LED_ON  = LOW;   // this board's built-in LED is active-low
const int LED_OFF = HIGH;

void connectWiFi() {
  WiFi.mode(WIFI_STA);  // station mode: join an existing network
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);

  // Blink fast while connecting
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    Serial.print(".");
    delay(250);
  }

  digitalWrite(LED_PIN, LED_ON);  // solid LED = connected
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  connectWiFi();
}

void loop() {
  // Reconnect if the connection drops
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi lost, reconnecting...");
    digitalWrite(LED_PIN, LED_OFF);
    WiFi.disconnect();
    connectWiFi();
  }
  delay(1000);
}