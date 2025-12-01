/// Robô com controle de temperatura usando PID
/// - pino 3: aquecedor/resfriador
/// - pino A1: sensor de temperatura
/// Valores de controle PWM:
///   0  -> resfriando (máximo)
///   50 -> desligado
///   100 -> aquecendo (máximo)

#define pSENSOR A1
#define pCONTROLE 3

// Parâmetros do PID
double kP = 1.0;
double kI = 0.5;
double kD = 0.8;

double error = 0;
double temperature;
double lastTemperature;

double P = 0;
double I = 0;
double D = 0;
double PID = 0;

double setPoint = 20;           // Temperatura desejada (20 ºC)
int controlePwm = 50;           // Valor inicial do PWM (neutro)
unsigned long lastTime = 0;


void setup() {
  Serial.begin(9600);
  pinMode(pSENSOR, INPUT);
  pinMode(pCONTROLE, OUTPUT);
  lastTime = millis();  // Inicializa tempo

}

void loop() {
 // Tempo decorrido (em segundos)
  unsigned long now = millis();
  double deltaTime = (now - lastTime) / 1000.0;
  lastTime = now;
  
  // Lê a temperatura (mapeia para 0 a 100 ºC)
  temperature = map(analogRead(pSENSOR), 0, 1023, 0, 100);

  // Calcula erro
  error = setPoint - temperature;

  // PID
  P = error * kP;
  I += error * kI*deltaTime;
  D = (lastTemperature - temperature)/deltaTime * kD;
  lastTemperature = temperature;

  // Soma tudo
  PID = P + I + D;

  // Atualiza temperatura anterior
  lastTemperature = temperature;

  // Ajusta controle para faixa do PWM
  controlePwm = PID + 50;

  // Garante que o PWM fique entre 0 e 100
  controlePwm = constrain(controlePwm, 0, 100);

  // Saída do controle
  analogWrite(pCONTROLE, map(controlePwm, 0, 100, 0, 255));

// Debug via serial
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.print(" | PWM: ");
  Serial.println(controlePwm);

  delay (100);
}
