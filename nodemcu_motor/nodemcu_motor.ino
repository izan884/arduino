// El "Hola Mundo" en ESP8266 es hacer parpadear el LED integrado (LED_BUILTIN)
void setup() {
  pinMode(LED_BUILTIN, OUTPUT); // Define el pin del LED como salida
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH); // Enciende el LED
  delay(1000);                     // Espera 1 segundo
  digitalWrite(LED_BUILTIN, LOW);  // Apaga el LED
  delay(1000);                     // Espera 1 segundo
}