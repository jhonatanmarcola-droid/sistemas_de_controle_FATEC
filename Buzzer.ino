// PINOS DO SENSOR
const int trigPin = 5;
const int echoPin = 6;

// PINO DO BUZZER (ativo)
const int buzzerPin = 9;

// Distâncias para controle do beep (em cm)
int d1 = 80;   // longe - beep lento
int d2 = 50;   // médio
int d3 = 30;   // perto
int d4 = 15;   // muito perto - beep rápido

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // buzzer desligado
}

void loop() {

  // ---- Disparo do sensor ----
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // ---- Leitura do tempo ----
  long duration = pulseIn(echoPin, HIGH, 25000);  // timeout de 25ms (4m)

  // Evitar leituras inválidas
  if (duration == 0) {
    Serial.println("Sem leitura...");
    noTone(buzzerPin);
    delay(100);
    return;
  }

  // ---- Conversão para distância ----
  long distance = duration * 0.0343 / 2;

  // ---- Exibir na serial ----
  Serial.print("Distancia: ");
  Serial.print(distance);
  Serial.println(" cm");

  // ---- Controle do buzzer ----
  if (distance > d1) {
    noTone(buzzerPin);         // Muito longe - silêncio
  }
  else if (distance > d2) {
    tone(buzzerPin, 2000);     // Longe
    delay(400);
    noTone(buzzerPin);
  }
  else if (distance > d3) {
    tone(buzzerPin, 2000);     // Médio
    delay(250);
    noTone(buzzerPin);
  }
  else if (distance > d4) {
    tone(buzzerPin, 2000);     // Perto
    delay(120);
    noTone(buzzerPin);
  }
  else {
    // Muito perto = beep contínuo
    tone(buzzerPin, 2000);
  }

  delay(60); // pequena atualização
}
