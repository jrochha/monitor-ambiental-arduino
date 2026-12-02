# Monitor Ambiental com Arduino

Estação de monitoramento que mede temperatura, umidade, qualidade do ar e turbidez da água, e mostra cada leitura num display OLED com uma classificação fácil de entender.

Projeto de robótica educacional voltado a temas de meio ambiente e ciências.

## O que o sistema mede

| Medida | Sensor | Como aparece no display |
| --- | --- | --- |
| Temperatura | DHT11 | Valor em °C |
| Umidade do ar | DHT11 | Valor em % |
| Qualidade do ar | MQ-135 | Leitura do sensor e categoria: Boa, Regular, Inadequada, Má, Péssima ou Crítica |
| Turbidez da água | Sensor de turbidez | Valor em NTU e categoria: Apropriado, Pouco apropriado ou Inapropriado |

O display alterna entre as quatro telas a cada 10 segundos.

## Destaques do código

- **Média de 800 leituras** do sensor de turbidez, convertida de tensão para NTU.
- **Classificação automática** das leituras em faixas, para que os estudantes interpretem os dados sem precisar decorar valores.
- **Troca de tela sem travar o programa**, usando `millis()`.
- **Verificação de falha** do sensor DHT11, com aviso no Monitor Serial.

## Componentes e ligações

| Componente | Pino |
| --- | --- |
| DHT11 (temperatura e umidade) | D2 |
| MQ-135 (qualidade do ar) | A0 |
| Sensor de turbidez | A1 |
| Display OLED SSD1306 128×64 (I2C, endereço 0x3C) | SDA / SCL |

Bibliotecas: `Adafruit GFX`, `Adafruit SSD1306` e `DHT sensor library`.

## Observação

A qualidade do ar é classificada a partir da leitura analógica do MQ-135, sem calibração em ppm. Serve para comparar ambientes e discutir o tema em aula, não como medição de laboratório.

## Autor

Thiago José da Rocha · [LinkedIn](https://www.linkedin.com/in/thiago-rocha-14a917125)
