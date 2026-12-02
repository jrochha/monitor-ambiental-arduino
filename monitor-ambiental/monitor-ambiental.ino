#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// Definições do Display OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Definições do sensor DHT11
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Definições dos pinos dos sensores
#define MQ135_PIN A0
#define TURBIDITY_PIN A1

unsigned long previousMillis = 0;
const long interval = 10000; // Intervalo de 10 segundos entre cada exibição

// Variável para controlar o estado de exibição
int displayState = 0;

// Variáveis para armazenar os valores lidos
float humidity = 0.0;
float temperature = 0.0;
int airQuality = 0;
float turbidityVoltage = 0.0;
float turbidityNTU = 0.0;

// Função para obter a categoria da qualidade do ar
String getAirQualityCategory(int airQuality) {
  if (airQuality <= 100) return "Boa";
  else if (airQuality <= 150) return "Regular";
  else if (airQuality <= 240) return "Inadequada";
  else if (airQuality <= 320) return "Má";
  else if (airQuality <= 399) return "Péssima";
  else return "Crítica";
}

// Função para obter a categoria da turbidez da água
String getTurbidityCategory(float turbidityNTU) {
  if (turbidityNTU <= 10.0) return "Apropriado";
  else if (turbidityNTU <= 50.0) return "Pouco apropriado";
  else return "Inapropriado";
}

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Falha ao inicializar o display SSD1306"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1); // Tamanho da fonte normal
  display.setTextColor(SSD1306_WHITE);

  // Inicialização do sensor DHT
  dht.begin();
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    switch (displayState) {
      case 0:
        // Mostrar dados de temperatura
        display.clearDisplay();
        display.setCursor(0, 0);
        display.setTextSize(1);
        display.println("TEMPERATURA:");

        display.setCursor(25, 20);
        display.setTextSize(2); // Tamanho da fonte maior
        display.print(temperature);
        display.println(" C");

        display.display();
        break;

      case 1:
        // Mostrar dados de umidade
        display.clearDisplay();
        display.setCursor(0, 0);
        display.setTextSize(1);
        display.println("UMIDADE:");

        display.setCursor(25, 20);
        display.setTextSize(2); // Tamanho da fonte maior
        display.print(humidity);
        display.println(" %");

        display.display();
        break;

      case 2:
        // Mostrar dados da qualidade do ar
        display.clearDisplay();
        display.setCursor(0, 0);
        display.setTextSize(1);
        display.println("QUALIDADE DO AR:");

        display.setCursor(0, 20);
        display.setTextSize(2); // Tamanho da fonte maior
        display.print(airQuality);
        display.print(" - ");
        display.println(getAirQualityCategory(airQuality));

        display.display();
        break;

      case 3:
        // Realizar leitura e cálculo da turbidez da água
        turbidityVoltage = 0;

        // Realiza a soma dos "i" valores de voltagem
        for (int i = 0; i < 800; i++) {
          turbidityVoltage += (float(analogRead(TURBIDITY_PIN)) / 1023) * 5;
        }

        // Calcula a média das leituras
        turbidityVoltage /= 800;
        turbidityVoltage = roundf(turbidityVoltage * 100) / 100.0; // Arredonda para duas casas decimais

        // Converte a voltagem para NTU
        turbidityNTU = (4.2 - turbidityVoltage) * (100.0 / 4.2);

        // Mostrar dados de turbidez da água
        display.clearDisplay();
        display.setCursor(0, 0);
        display.setTextSize(1);
        display.println("TURBIDEZ:");

        display.setCursor(0, 20);
        display.setTextSize(1);
        display.print("NTU: ");
        display.print(turbidityNTU); // Exibir valor de NTU
        display.setCursor(0, 35);
        display.setTextSize(2); // Tamanho da fonte maior
        display.println(getTurbidityCategory(turbidityNTU)); // Exibir categoria

        display.display();
        break;
    }

    // Incrementar o estado de exibição
    displayState++;
    if (displayState > 3) {
      displayState = 0; // Reiniciar estado após exibir todos os dados
    }
  }

  // Leitura dos sensores DHT e MQ135
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();
  airQuality = analogRead(MQ135_PIN);

  // Verificação de erro nos sensores DHT11
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println(F("Falha ao ler o sensor DHT!"));
    return;
  }

  // Aguardar um curto intervalo para permitir a leitura dos sensores
  delay(100);
}
