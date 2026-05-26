#include "DHT.h"
#include <Servo.h>

#define DHT11_PIN 2

#define LED_VERDE 6
#define LED_VERMELHO 7

#define BOTAO_AUMENTA 5
#define BOTAO_DIMINUI 4

#define SERVO_PIN 3

DHT dht11(DHT11_PIN, DHT11);
Servo meuServo;

// valor inicial do limite
int limiteUmidade = 75;
int UmidadeAnterior = 0;
// controle de clique
int estadoAnteriorAumenta = HIGH;
int estadoAnteriorDiminui = HIGH;

// Variaveis para o cronômetro do DHT11 (Substitui o delay)
unsigned long tempoAnteriorDHT = 0;
const long intervaloDHT = 2000; // 2 segundos

void setup() {
  Serial.begin(9600);
  
  dht11.begin();

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  // botões usando pull-up interno (liga o pino ao GND com o botão)
  pinMode(BOTAO_AUMENTA, INPUT);
  pinMode(BOTAO_DIMINUI, INPUT);

  meuServo.attach(SERVO_PIN);
  meuServo.write(0);

}

void loop() {
  // 1. LEITURA DOS BOTÕES (Roda o tempo todo)

  int estadoBotaoAumenta = digitalRead(BOTAO_AUMENTA);
  int estadoBotaoDiminui = digitalRead(BOTAO_DIMINUI);

  // botão aumentar
  if (estadoBotaoAumenta == LOW && estadoAnteriorAumenta == HIGH) {
    limiteUmidade += 5;
    if (limiteUmidade > 100) limiteUmidade = 100;

    Serial.print("Novo limite: ");
    Serial.print(limiteUmidade);
    Serial.println("%");
    
    // Pequeno delay APENAS para debounce do botão (não trava o sistema)
    delay(50); 
  }

  // botão diminuir
  if (estadoBotaoDiminui == LOW && estadoAnteriorDiminui == HIGH) {
    limiteUmidade -= 5;
    if (limiteUmidade < 0) limiteUmidade = 0;

    Serial.print("Novo limite: ");
    Serial.print(limiteUmidade);
    Serial.println("%");
    
    delay(50);
  }

  estadoAnteriorAumenta = estadoBotaoAumenta;
  estadoAnteriorDiminui = estadoBotaoDiminui;


  // 2. LEITURA DO DHT E ATUALIZAÇÃO DO SERVO (A cada 2 seg)

  unsigned long tempoAtual = millis();

  // Verifica se já se passaram 2000ms desde a última leitura
  if (tempoAtual - tempoAnteriorDHT >= intervaloDHT) {
    // Salva o tempo atual para a próxima leitura
    tempoAnteriorDHT = tempoAtual;

    float humi = dht11.readHumidity();

    if (isnan(humi)) {
      Serial.println("Erro no DHT11");
      return; // Sai do if para tentar novamente na próxima rodada
    }
    
    if (humi>UmidadeAnterior){
      meuServo.write(30);
      delay(1000);
      meuServo.write(90);
      UmidadeAnterior = humi;
      Serial.println("umidade aumentou!");
    }else if (humi<UmidadeAnterior){
      meuServo.write(150);
      delay(1000);
      meuServo.write(90);
      UmidadeAnterior = humi;
      Serial.println("umidade abaixou!");
    }

    Serial.print("Umidade atual: ");
    Serial.print(humi);
    Serial.println("%");

    Serial.print("Limite atual: ");
    Serial.print(limiteUmidade);
    Serial.println("%");

    // CONTROLE DOS LEDs E SERVO
    if (humi > limiteUmidade) {
      digitalWrite(LED_VERMELHO, HIGH);
      digitalWrite(LED_VERDE, LOW);
      Serial.println("Umidade acima do limite");
    } else {
      digitalWrite(LED_VERDE, HIGH);
      digitalWrite(LED_VERMELHO, LOW);
      Serial.println("Umidade abaixo do limite");
    }
    Serial.println("----------------");
  }
}