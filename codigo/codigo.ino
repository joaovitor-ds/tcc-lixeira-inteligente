#include <Servo.h>

const int PIN_TRIG = 7;  
const int PIN_ECHO = 6; 

const int PIN_IR = 4; 

const int PIN_SERVO = 9; 

const int PIN_LED_VERDE = 10; 
const int PIN_LED_VERMELHO = 8; 

Servo servoMotor; 
long duracao;     
int distanciaCm;  

const int DISTANCIA_CHEIO_CM = 5;

const int ANGULO_FECHADO = 0;  
const int ANGULO_ABERTO = 90; 

void setup() {
 
  servoMotor.attach(PIN_SERVO);
  servoMotor.write(ANGULO_FECHADO); 

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  pinMode(PIN_IR, INPUT); 
  
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);
  
  digitalWrite(PIN_LED_VERDE, HIGH);   
  digitalWrite(PIN_LED_VERMELHO, LOW); 
  
  Serial.begin(9600);
  Serial.println("Lixeira Inteligente Iniciada!");
}


int medirDistancia() {
  
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  
  duracao = pulseIn(PIN_ECHO, HIGH);

  
  distanciaCm = duracao * 0.034 / 2;

  return distanciaCm;
}

void loop() {
  
  distanciaCm = medirDistancia();

  Serial.print("Distância: ");
  Serial.print(distanciaCm);
  Serial.println(" cm");

  if (distanciaCm <= DISTANCIA_CHEIO_CM && distanciaCm > 0) {

    digitalWrite(PIN_LED_VERMELHO, HIGH);
    digitalWrite(PIN_LED_VERDE, LOW);
    Serial.println("STATUS: CHEIO");
  } else {
 
    digitalWrite(PIN_LED_VERMELHO, LOW);
    digitalWrite(PIN_LED_VERDE, HIGH);
    Serial.println("STATUS: VAZIO/NORMAL");
  }

  int irStatus = digitalRead(PIN_IR);

  if (irStatus == HIGH) {
    
    Serial.println("IR DETECTADO: Abrindo tampa...");
    servoMotor.write(ANGULO_ABERTO);
    delay(2000); 
  } else {
    
    Serial.println("IR LIVRE: Fechando tampa...");
    servoMotor.write(ANGULO_FECHADO);
  }

  delay(500);
}
