#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
const char* ssid     = "FORERO";
const char* password = "Mercedes321";
ESP8266WebServer server(80); // HTTP server on port 80
void setup() {
 Serial.begin(9600);    
 WiFi.disconnect(); // Disconnect AP
 WiFi.mode(WIFI_STA);  
 WiFi.begin(ssid, password); // Connect to WIFI network
// Wait for connection
 while (WiFi.status() != WL_CONNECTED) {
  delay(500);
  Serial.println(".-");
 }
 Serial.print("Connected to ");
 Serial.println(ssid);
 Serial.print("IP address: ");
 Serial.println(WiFi.localIP());
	  server.on("/ledon", []() {
	    server.send(200, "text/plain", "LED encendido");
	    Serial.println("Encendido");
	  });
	

	  server.on("/ledoff", []() {
	    server.send(200, "text/plain", "LED apagado");
	    Serial.println("Apagado");
	  });
server.begin(); // Start HTTP server
 Serial.println("HTTP server started.");
}
void loop() {
 server.handleClient();
}
