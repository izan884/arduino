#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

IPAddress ip(192,168,1,50);
IPAddress gateway(192,168,1,1);
IPAddress subnet(255,255,255,0);



// ====== CONFIGURACIÓN WIFI ======
const char* ssid = "FORERO";
const char* password = "Mercedes321";

// ====== PIN A CONTROLAR ======
#define PIN_CONTROL D1   // GPIO5

ESP8266WebServer server(80);
bool estado = false;

// ====== HTML ======
String paginaHTML() {
  String html = "<!DOCTYPE html><html>";
  html += "<head><meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<style>";
  html += "body{font-family:Arial;text-align:center;background:#111;color:white;}";
  html += "button{padding:20px 40px;font-size:24px;margin:20px;border:none;border-radius:10px;}";
  html += ".on{background:green;color:white;}";
  html += ".off{background:red;color:white;}";
  html += "</style></head><body>";
  html += "<h1>ESP8266 Servidor Web</h1>";
  html += "<p>Estado: ";
  html += (estado ? "ENCENDIDO" : "APAGADO");
  html += "</p>";

  if (estado) {
    html += "<a href='/off'><button class='off'>APAGAR</button></a>";
  } else {
    html += "<a href='/on'><button class='on'>ENCENDER</button></a>";
  }

  html += "</body></html>";
  return html;
}

// ====== RUTAS ======
void handleRoot() {
  server.send(200, "text/html", paginaHTML());
}

void handleOn() {
  estado = true;
  digitalWrite(PIN_CONTROL, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff() {
  estado = false;
  digitalWrite(PIN_CONTROL, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

// ====== SETUP ======
void setup() {
  Serial.begin(115200);
  pinMode(PIN_CONTROL, OUTPUT);
  digitalWrite(PIN_CONTROL, LOW);

 // WiFi.config(ip, gateway, subnet);
  WiFi.begin(ssid, password);

  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
  Serial.println("Servidor iniciado");
}

// ====== LOOP ======
void loop() {
  server.handleClient();
}
