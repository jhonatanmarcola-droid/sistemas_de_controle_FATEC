#include <LiquidCrystal.h> 
#include <DHT.h> 
#define DHTPIN 2 
#define DHTTYPE DHT11 
#define pSENSOR A5 
DHT dht(DHTPIN, DHTTYPE); 
//LiquidCrystal lcd(8, 9, 4, 5, 6, 7); 
// Pinos de controle 
#define PIN_AQUECEDOR 10 
#define PIN_RESFRIADOR 11 
// Setpoint e histerese 
f
 loat setpoint = 28.0; 
f
 loat histerese = 0.5; 
f
 loat t; 
f
 loat tp; 
void setup() { 
//lcd.begin(16, 2); 
Serial.begin(9600); 
dht.begin(); 
pinMode(pSENSOR, INPUT); 
pinMode(PIN_AQUECEDOR, OUTPUT); 
pinMode(PIN_RESFRIADOR, OUTPUT); 
digitalWrite(PIN_AQUECEDOR, LOW); 
  digitalWrite(PIN_RESFRIADOR, LOW); 
} 
 
void loop() { 
  delay(200); 
  float t = dht.readTemperature(); 
  // Lê a temperatura (mapeia para 0 a 100 ºC) 
  tp = map(analogRead(pSENSOR), 0, 1023, 0, 50); 
  float h = dht.readHumidity(); 
 
 // if (isnan(t) || isnan(h)) { 
 //   lcd.clear(); 
 //   lcd.setCursor(0, 0); 
 //   lcd.print("Erro no sensor"); 
 //   return; 
 // } 
 
  // Controle ON/OFF com histerese 
  if (tp < setpoint - histerese) { 
    // Liga aquecedor 
    digitalWrite(PIN_AQUECEDOR, HIGH); 
    digitalWrite(PIN_RESFRIADOR, LOW); 
  } else if (tp > setpoint + histerese) { 
    // Liga resfriador 
    digitalWrite(PIN_AQUECEDOR, LOW); 
    digitalWrite(PIN_RESFRIADOR, HIGH); 
  } else { 
    // Desliga ambos 
    digitalWrite(PIN_AQUECEDOR, LOW); 
    digitalWrite(PIN_RESFRIADOR, LOW); 
  } 
 
  // Exibe no display 
 // lcd.clear(); 
 // lcd.setCursor(0, 0); 
 // lcd.print("Temp: "); 
 // lcd.print(t); 
 // lcd.print(char(223)); 
 // lcd.print("C"); 
 
 // lcd.setCursor(0, 1); 
 // lcd.print("Set: "); 
 // lcd.print(setpoint); 
 // lcd.print(char(223)); 
 // lcd.print("C"); 
 
  // Exibe no serial 
  Serial.print("Temperatura: "); 
  Serial.println(t); 
  Serial.print(" C - "); 
  Serial.print("Umidade: "); 
  Serial.print(h); 
  Serial.println(" %"); 
   
   // Exibe no serial analogico 
  Serial.print("Temperatura: "); 
Serial.println(tp); 
Serial.print(" C - "); 
Serial.print(setpoint); 
Serial.print(" C - "); 
}