// ===============================
// PINES L298 - MOTOR ÚNICO
// ===============================
#define IN1 D1   // GPIO5
#define IN2 D2   // GPIO4
//#define ENA D5   // GPIO14 (PWM)

// ===============================
// CONFIGURACIÓN PWM
// ===============================
//#define PWM_FREQ 1000
//#define PWM_RES 1023

// ===============================
// SETUP
// ===============================
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  //pinMode(ENA, OUTPUT);

  //analogWriteFreq(PWM_FREQ); //función EXCLUSIVA del ESP8266 configura frecuencia del PWM
  //analogWriteRange(PWM_RES); //función propia del ESP8266 que sirve para:definir rango


}

// ===============================
// FUNCIONES MOTOR
// ===============================
//void motorForward(int speed) {

void motorForward() {
  //speed = constrain(speed, 0, PWM_RES);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  //analogWrite(ENA, speed);
}

//void motorBackward(int speed) {
//  speed = constrain(speed, 0, PWM_RES);
//  digitalWrite(IN1, LOW);
//  digitalWrite(IN2, HIGH);
//  analogWrite(ENA, speed);
//}

void stopMotor() {
  //analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

// ===============================
// LOOP DE PRUEBA
// ===============================
void loop() {

  // Avanzar
  motorForward();
  delay(20000);

  // Parar
  stopMotor();
  delay(5000);

  // Retroceder
  //motorBackward(600);
  //delay(3000);

  //stopMotor();
  //delay(2000);
}
