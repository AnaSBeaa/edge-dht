# Vinheria Agnello - Sistema de Monitoramento Inteligente

![Arduino](https://img.shields.io/badge/Arduino-Uno-blue)
![C++](https://img.shields.io/badge/Linguagem-C%2B%2B-orange)

---

# Índice

* [Descrição do Projeto](#-descrição-do-projeto)
* [Status do Projeto](#-status-do-projeto)
* [Funcionalidades](#️-funcionalidades)
* [Demonstração da Aplicação](#-demonstração-da-aplicação)
* [Acesso ao Projeto](#️-como-utilizar-o-projeto)
* [Tecnologias Utilizadas](#-tecnologias-utilizadas)
* [Pessoas Contribuidoras](#-pessoas-contribuidoras)
* [Pessoas Desenvolvedoras](#-pessoas-desenvolvedoras-do-projeto)
* [Licença](#-licença)

---

# Imagem de Capa
![imagem-simulador](img/simulador-arduino.png)

---

## Descrição do Projeto

O projeto Vinheria Agnello foi desenvolvido utilizando Arduino com o objetivo de monitorar as condições ambientais ideais para armazenamento de vinhos.

O sistema utiliza sensores para medir:

- Luminosidade;
- Temperatura;
- Umidade.

Com base nessas leituras, o sistema ativa LEDs, buzzer e mensagens em um display LCD para informar o estado do ambiente.


---

#  Funcionalidades

O sistema possui as seguintes funcionalidades:

- Monitoramento da luminosidade com sensor LDR;
- Monitoramento da temperatura com sensor DHT22;
- Monitoramento da umidade com sensor DHT22;
- Exibição de mensagens em display LCD 16x2 I2C;
- Alertas visuais utilizando LEDs;
- Alertas sonoros utilizando buzzer;
- Média automática de 5 leituras dos sensores;
- Atualização dos dados a cada 5 segundos;
- Sistema de prioridade para mensagens no LCD.

### Estados monitorados

| Situação | Resposta do Sistema |
|---|---|
| Ambiente escuro | LED verde |
| Ambiente meia luz | LED amarelo |
| Ambiente muito claro | LED vermelho + buzzer |
| Temperatura fora da faixa ideal | LED amarelo + buzzer |
| Umidade fora da faixa ideal | LED vermelho + buzzer |
| Ambiente ideal | Mensagem “Tudo OK” |

---

# Demonstração da Aplicação

O sistema monitora continuamente:

- luminosidade;
- temperatura;
- umidade.

Conforme as condições do ambiente, LEDs, buzzer e LCD são acionados automaticamente.

---

# Como Utilizar o Projeto

## 1. Montagem do Circuito

Conecte os componentes ao Arduino utilizando os seguintes pinos:

| Componente | Pino Arduino |
|---|---|
| LDR | A0 |
| LED Verde | 2 |
| LED Amarelo | 3 |
| LED Vermelho | 4 |
| Buzzer | 5 |
| DHT22 | 6 |
| LCD SDA | A4 |
| LCD SCL | A5 |

---

## 2. Instalar Bibliotecas

Instale as seguintes bibliotecas na IDE Arduino:

- DHT Sensor Library (Adafruit)
- LiquidCrystal I2C

Inclua as bibliotecas no código:

- #include <DHT.h>
- #include <LiquidCrystal_I2C.h>
---

## 3. Executar o Código

- Abra o código do projeto na IDE Arduino;
- Selecione a placa Arduino correta;
- Faça o upload do código;
- Abra o monitor serial para visualizar as leituras;
- Observe as mensagens no LCD e os alertas do sistema.

---

# Tecnologias Utilizadas

O projeto foi desenvolvido utilizando:

- Arduino UNO;
- Linguagem C/C++;
- Sensor DHT22;
- Sensor LDR;
- LCD 16x2 I2C;
- IDE Arduino.

---

# Onde Encontrar Ajuda

Caso encontre problemas no projeto, você pode buscar ajuda em:

- Documentação oficial do Arduino;
- Fóruns da comunidade Arduino;
- Documentação das bibliotecas DHT e LiquidCrystal_I2C;
- Monitor Serial da IDE Arduino para depuração.

---

# Autores do Projeto
| Nome | RM |
|---|---|
| Ana Beatriz Santos | 569087|
| Paloma Cordeiro | 571460 |
| Yasmin Paiva | 572363 |