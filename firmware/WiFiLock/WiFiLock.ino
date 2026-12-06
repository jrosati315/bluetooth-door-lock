#include <Stepper.h>
#include <WebServer.h>
#include <WiFi.h>
#include "arduino_secrets.h"

WebServer server(80);
Stepper motor(2048, 27, 25, 26, 33);
const int redPin = 18;
const int greenPin = 19;
// Last completed command since boot. There is no bolt-position sensor.
String lastMove;

void moveLock(bool unlock) {
  if (server.header("X-Lock-Key") != LOCK_KEY) {
    server.send(403, "text/plain", "Check the X-Lock-Key header.");
    return;
  }
  String command = unlock ? "Unlock" : "Lock";
  if (lastMove == command) {
    server.send(200, "text/plain", command + " already commanded. Motor stayed still.");
    return;
  }
  analogWrite(redPin, 255);
  analogWrite(greenPin, 190);
  motor.step(unlock ? 512 : -512);
  lastMove = command;
  analogWrite(redPin, unlock ? 0 : 255);
  analogWrite(greenPin, unlock ? 255 : 0);
  Serial.println(command + " movement finished.");
  server.send(200, "text/plain", command + " movement finished.");
}

void setup() {
  Serial.begin(115200);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  analogWrite(redPin, 0);
  analogWrite(greenPin, 0);
  motor.setSpeed(10);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Connecting to home Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
  }
  const char* headers[] = {"X-Lock-Key"};
  server.collectHeaders(headers, 1);
  server.on("/status", HTTP_GET, []() {
    server.send(200, "text/plain", "ESP32 is online");
  });
  server.on("/lock", HTTP_POST, []() { moveLock(false); });
  server.on("/unlock", HTTP_POST, []() { moveLock(true); });
  server.begin();
  Serial.print("Wi-Fi lock bench test ready at ");
  Serial.println(WiFi.localIP());
}

void loop() {
  server.handleClient();
  delay(2);
}
