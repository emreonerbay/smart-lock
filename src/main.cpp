#include <Arduino.h>
#include <WiFi.h>
#include <ESP32Servo.h>
#include <esp_system.h>
#include "secrets.h"

const int LED_PIN = 2;
const int LED_ON  = LOW;   // this board's built-in LED is active-low
const int LED_OFF = HIGH;

const int SERVO_PIN      = 13;
const int LOCKED_ANGLE   = 10;  // avoid the mechanical end stop at 0
const int UNLOCKED_ANGLE = 90;

Servo lockServo;
int currentAngle = LOCKED_ANGLE;  // remember where the servo is

// If the last reset was caused by a voltage drop (brownout),
// blink the LED very fast for 3 seconds so it's visible without a computer.
void checkResetReason() {
  esp_reset_reason_t reason = esp_reset_reason();
  Serial.print("Reset reason code: ");
  Serial.println((int)reason);

  if (reason == ESP_RST_BROWNOUT) {
    Serial.println("Brownout reset detected (voltage dropped)!");
    for (int i = 0; i < 60; i++) {
      digitalWrite(LED_PIN, (i % 2 == 0) ? LED_ON : LED_OFF);
      delay(50);
    }
  }
}

// Move the servo gradually (1 degree at a time) to reduce the current spike,
// then release it so it doesn't draw holding current between moves.
void moveServo(int targetAngle) {
  lockServo.attach(SERVO_PIN, 500, 2400);

  int step = (targetAngle > currentAngle) ? 1 : -1;
  for (int angle = currentAngle; angle != targetAngle; angle += step) {
    lockServo.write(angle);
    delay(10);  // 10 ms per degree: about 0.8 s for 80 degrees
  }
  lockServo.write(targetAngle);
  delay(200);   // let it settle at the final angle

  lockServo.detach();
  currentAngle = targetAngle;
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);  // station mode: join an existing network
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);

  // Blink while connecting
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

  checkResetReason();

  lockServo.setPeriodHertz(50);  // standard servo signal: 50 pulses per second
  moveServo(LOCKED_ANGLE);       // start locked (fail-secure)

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

  // Servo test: unlock, wait, lock, wait
  moveServo(UNLOCKED_ANGLE);
  Serial.println("Unlocked");
  delay(2000);

  moveServo(LOCKED_ANGLE);
  Serial.println("Locked");
  delay(2000);
}