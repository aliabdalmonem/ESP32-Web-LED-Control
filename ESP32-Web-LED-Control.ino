#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_Control";
const char* password = "12345678";

WebServer server(80);

#define LED 2

void setup() {
  pinMode(LED, OUTPUT);

  Serial.begin(115200);

  WiFi.softAP(ssid, password);

  Serial.println("WiFi Started");
  Serial.println(WiFi.softAPIP());

  server.on("/", [](){
    server.send(200, "text/html",
    "<html><body style='text-align:center;font-family:Arial;'>"
    "<h1>ESP32 CONTROL</h1>"
    "<a href='/on'><button style='width:180px;height:180px;border-radius:50%;background:green;color:white;font-size:40px;'>ON</button></a>"
    "<br><br>"
    "<a href='/off'><button style='width:180px;height:180px;border-radius:50%;background:red;color:white;font-size:40px;'>OFF</button></a>"
    "</body></html>");
  });

  server.on("/on", [](){
    digitalWrite(LED, HIGH);
    server.send(200, "text/plain", "LED ON");
  });

  server.on("/off", [](){
    digitalWrite(LED, LOW);
    server.send(200, "text/plain", "LED OFF");
  });

  server.begin();
}

void loop() {
  server.handleClient();
}
