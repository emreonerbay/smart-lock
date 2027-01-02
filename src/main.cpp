#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include <esp_system.h>
#include "secrets.h"

const int LED_PIN = 2;
const int LED_ON  = LOW;   // this board's built-in LED is active-low
const int LED_OFF = HIGH;

const int SERVO_PIN      = 13;
const int LOCKED_ANGLE   = 05;  // avoid the mechanical end stop at 0
const int UNLOCKED_ANGLE = 90;

Servo lockServo;
bool isLocked = true;  // current lock state

WebServer server(80);  // port 80: default port for HTTP

// Main page: shows the state and two buttons
void handleRoot() {
  String page = "<h1>Smart Lock</h1>";
  page += isLocked ? "<p>Status: LOCKED</p>" : "<p>Status: UNLOCKED</p>";
  page += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  page += "<style>button { width: 100%; padding: 26px; margin-top: 16px; font-size: 28px; }</style>";
  page += "<form action='/lock' method='POST'><button>Lock</button></form>";
  page += "<form action='/unlock' method='POST'><button>Unlock</button></form>";
  server.send(200, "text/html", page);
}

// Send the browser back to the main page
void goHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void moveServo(int targetAngle);  // defined further down

// The only place that changes the lock: servo, state and LED together
void setLocked(bool locked) {
  if (locked == isLocked) return;  // already there, nothing to do

  moveServo(locked ? LOCKED_ANGLE : UNLOCKED_ANGLE);
  isLocked = locked;
  digitalWrite(LED_PIN, isLocked ? LED_OFF : LED_ON);  // LED on = unlocked
  Serial.println(isLocked ? "Locked" : "Unlocked");
}

void handleLock() {
  setLocked(true);
  goHome();
}

void handleUnlock() {
  setLocked(false);
  goHome();
}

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

// Move the servo straight to the target angle
void moveServo(int targetAngle) {
  if (!lockServo.attached()) lockServo.attach(SERVO_PIN, 500, 2400);

  
  lockServo.write(targetAngle);
  delay(500); // give the servo time to get there

  // Stop the signal cleanly: cutting a pulse short make the servo
  // read it as a smaller angle and move
  lockServo.release(); // no new pulses after the current one
  delay(40);           // wait two signal periods (20 ms each)
  lockServo.detach(); // disabled for the test
  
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

    digitalWrite(LED_PIN, isLocked ? LED_OFF : LED_ON);  // LED on = unlocked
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
    
  server.on("/", handleRoot);  // when "/" is requested, call handleRoot
  server.on("/lock", HTTP_POST, handleLock);
  server.on("/unlock", HTTP_POST, handleUnlock);
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  // Reconnect if the connection drops
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi lost, reconnecting...");
    digitalWrite(LED_PIN, LED_OFF);
    WiFi.disconnect();
    connectWiFi();
  }
  
  server.handleClient();  // answer any waiting browser request
}