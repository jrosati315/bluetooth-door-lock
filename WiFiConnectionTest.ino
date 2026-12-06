#include <WiFi.h>
#include "arduino_secrets.h"
#include <WebServer.h>

WebServer server(80);

void setup() {
  Serial.begin(115200);
  delay(500);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Connecting to home Wi-Fi...");

  unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 30000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connected. ESP32 local IP address:");
    Serial.println(WiFi.localIP());
    server.on("/status", HTTP_GET, []() {
     Serial.println("Received a status request");
     server.send(200, "text/plain", "ESP32 is online");
    });
    server.begin();
  } else {
    Serial.println("Connection failed. Check credentials and 2.4 GHz Wi-Fi availability, then press EN/reset to retry.");
  }
}

void loop() {
  server.handleClient();
  delay(2);
}
