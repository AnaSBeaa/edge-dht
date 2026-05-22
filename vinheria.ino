#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// ===== PINOS =====
const int LDR_PIN = A0;
const int LED_VERDE = 2;
const int LED_AMARELO = 3;
const int LED_VERMELHO = 4;
const int BUZZER = 5;
const int DHT_PIN = 6;

// ===== CONFIGURAÇÕES =====
#define DHT_TIPO DHT11

DHT dht(DHT_PIN, DHT_TIPO);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== LIMIARES =====
const int LIMITE_ALERTA = 400;
const int LIMITE_PROBLEMA = 700;

const float TEMP_MIN = 10.0;
const float TEMP_MAX = 15.0;

const float UMID_MIN = 50.0;
const float UMID_MAX = 70.0;

// ===== CONTROLE DE TEMPO =====
unsigned long tempoAnterior = 0;
const unsigned long intervalo = 5000;

// ===== SETUP =====
void setup() {

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  Serial.begin(9600);

  dht.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Vinheria");

  lcd.setCursor(0, 1);
  lcd.print("Agnello");
}

// ===== LOOP =====
void loop() {

  unsigned long agora = millis();

  // Atualiza a cada 5 segundos
  if (agora - tempoAnterior >= intervalo) {

    tempoAnterior = agora;

    // =====================================
    // MÉDIA DE 5 LEITURAS
    // =====================================
    float somaTemp = 0;
    float somaUmid = 0;
    int somaLuz = 0;

    for (int i = 0; i < 5; i++) {

      somaTemp += dht.readTemperature();
      somaUmid += dht.readHumidity();
      somaLuz += analogRead(LDR_PIN);
    }

    float temperatura = somaTemp / 5.0;
    float umidade = somaUmid / 5.0;
    int luminosidade = somaLuz / 5;

    // =====================================
    // VERIFICA ERRO
    // =====================================
    if (isnan(temperatura) || isnan(umidade)) {

      lcd.setCursor(0,0);
      lcd.print("Erro Sensor    ");

      return;
    }

    // =====================================
    // SERIAL
    // =====================================
    Serial.print("Luminosidade: ");
    Serial.println(luminosidade);

    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.println(" C");

    Serial.print("Umidade: ");
    Serial.print(umidade);
    Serial.println(" %");

    // =====================================
    // RESET LEDS
    // =====================================
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, LOW);
    digitalWrite(LED_VERMELHO, LOW);

    bool buzzerLigado = false;

    // =====================================
    // PRIORIDADE DOS LEDS
    // =====================================

    // UMIDADE
    if (umidade < UMID_MIN || umidade > UMID_MAX) {

      digitalWrite(LED_VERMELHO, HIGH);

      buzzerLigado = true;
    }

    // TEMPERATURA
    else if (temperatura < TEMP_MIN ||
             temperatura > TEMP_MAX) {

      digitalWrite(LED_AMARELO, HIGH);

      buzzerLigado = true;
    }

    // ILUMINAÇÃO
    else {

      if (luminosidade < LIMITE_ALERTA) {

        digitalWrite(LED_VERDE, HIGH);
      }
      else if (luminosidade >= LIMITE_ALERTA &&
               luminosidade < LIMITE_PROBLEMA) {

        digitalWrite(LED_AMARELO, HIGH);
      }
      else {

        digitalWrite(LED_VERMELHO, HIGH);

        buzzerLigado = true;
      }
    }

    // =====================================
    // PRIORIDADE DAS MENSAGENS
    // =====================================

    String mensagemLCD = "Tudo OK";

    // PRIORIDADE 1 - UMIDADE
    if (umidade < UMID_MIN) {

      mensagemLCD = "Umid Baixa";
    }
    else if (umidade > UMID_MAX) {

      mensagemLCD = "Umid Alta";
    }

    // PRIORIDADE 2 - TEMPERATURA
    else if (temperatura < TEMP_MIN) {

      mensagemLCD = "Temp Baixa";
    }
    else if (temperatura > TEMP_MAX) {

      mensagemLCD = "Temp Alta";
    }

    // PRIORIDADE 3 - ILUMINAÇÃO
    else if (luminosidade >= LIMITE_PROBLEMA) {

      mensagemLCD = "Muito Claro";
    }
    else if (luminosidade >= LIMITE_ALERTA) {

      mensagemLCD = "Meia Luz";
    }

    // =====================================
    // LCD
    // =====================================

    // Linha 1
    lcd.setCursor(0,0);

    lcd.print("T:");
    lcd.print(temperatura,1);

    lcd.print(" U:");
    lcd.print(umidade,0);

    lcd.print("   ");

    // Linha 2
    lcd.setCursor(0,1);
    lcd.print("                ");

    lcd.setCursor(0,1);
    lcd.print(mensagemLCD);

    // =====================================
    // BUZZER
    // =====================================

    if (buzzerLigado) {

      tone(BUZZER, 1000);
    }
    else {

      noTone(BUZZER);
    }
  }
}
 if (temperatura >= TEMP_MIN && temperatura <= TEMP_MAX) {
      lcd.print("Temp OK ");
      lcd.print(temperatura);
      lcd.print("C");
    }
  }

  // Monitor Serial
  Serial.print("Luz: ");
  Serial.print(luminosidade);
  Serial.print(" | Temp: ");
  Serial.print(temperatura);
  Serial.print(" C | Umidade: ");
  Serial.print(umidade);
  Serial.println(" %");
}