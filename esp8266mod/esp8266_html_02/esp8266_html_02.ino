#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "FORERO";
const char* password = "Mercedes321";

ESP8266WebServer server(80);

#define LED_PIN 2   // GPIO2 (LED integrado)

bool estado = false;  // false = apagado, true = encendido

// ================= HTML =================
const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>ESP8266 LED</title>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body{ font-family:Arial; text-align:center; margin-top:40px;}
button{ font-size:24px; padding:15px 30px; }
.encender{ background:#2ecc71; color:white;}
.apagar{ background:#e74c3c; color:white;}
</style>
</head>
<body>

<h1>Control LED ESP8266</h1>

<button id="btn" class="encender" onclick="toggle()">ENCENDER</button>

<script>
let estado = false;

function toggle(){
  fetch(estado ? '/off' : '/on')
  .then(() => {
    estado = !estado;
    actualizar();
  });
}

function actualizar(){
  const btn = document.getElementById('btn');
  if(estado){
    btn.innerHTML = 'APAGAR';
    btn.className = 'apagar';
  }else{
    btn.innerHTML = 'ENCENDER';
    btn.className = 'encender';
  }
}
</script>

</body>
</html>
)rawliteral";
// ========================================

// ---------- RUTAS ----------
void handleRoot() {
  server.send_P(200, "text/html", HTML);
}

void handleOn() {
  estado = true;
  digitalWrite(LED_PIN, LOW);   // LED ON
  server.send(200, "text/plain", "ON");
}

void handleOff() {
  estado = false;
  digitalWrite(LED_PIN, HIGH);  // LED OFF
  server.send(200, "text/plain", "OFF");
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // LED apagado al inicio

  WiFi.begin(ssid, password);
  Serial.print("Conectando");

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

void loop() {
  server.handleClient();
}
