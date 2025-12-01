#include <Servo.h>

Servo garra;                 // Servo da garra
int pinoPoten = A1;          // Pino do potenciômetro
int pinoServo = 5;           // Pino do servo
int angulo = 0;
int ultimoAngulo = -1;

void setup() {
  Serial.begin(9600);
  garra.attach(pinoServo);

  pinMode(pinoPoten, INPUT);

  Serial.println("=== Controle de Servo com Potenciometro ===");
  Serial.println("Gire o potenciometro para mover o servo...");
}

void loop() {
  int leitura = analogRead(pinoPoten);          // Lê o potenciômetro
  angulo = map(leitura, 0, 1023, 0, 180);       // Converte para ângulo do servo

  // Só mostra no log se o ângulo mudou
  if (angulo != ultimoAngulo) {
    Serial.print("Leitura POT = ");
    Serial.print(leitura);
    Serial.print("  |  Servo = ");
    Serial.print(angulo);
    Serial.println(" graus");

    ultimoAngulo = angulo;
  }

  garra.write(angulo);     // Move o servo para o ângulo desejado
  delay(10);
}
