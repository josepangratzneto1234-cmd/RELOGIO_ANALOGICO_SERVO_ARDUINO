# Relógio Analógico com Servomotor e Arduino

Projeto de um relógio analógico de ponteiro único desenvolvido em C++ (com Programação Orientada a Objetos) para Arduino Uno. Um servomotor representa a hora, o minuto ou o segundo conforme o botão selecionado pelo usuário.

## Funcionalidades
- Controle de tempo via `millis()` com suporte a horário inicial manual (`setarHorario`).
- Seleção de modo através de três botões com resistor interno (`INPUT_PULLUP`):
  - **Hora** (0 a 11h mapeados em 180° a 0°)
  - **Minuto** (0 a 59 min mapeados em 180° a 0°)
  - **Segundo** (0 a 59 s mapeados em 180° a 0°)
- Exibição do modo atual e do horário completo no Monitor Serial (`9600 bps`).

## Componentes Utilizados
- 1× Arduino Uno
- 1× Micro servomotor (ex.: SG90)
- 3× Push buttons (botões táteis)
- Protoboard e jumpers

## Pinagem
| Componente | Pino no Arduino |
| :--- | :--- |
| Servomotor (Sinal) | `9` |
| Botão Hora | `13` |
| Botão Minuto | `12` |
| Botão Segundo | `11` |
| Alimentação (Servo) | `5V` e `GND` |

## Diagrama de Montagem
![Esquema do circuito](circuito.png)
*(Salve a imagem do Tinkercad como `circuito.png` na mesma pasta do repositório para ela aparecer aqui.)*

## Como Usar
1. Monte o circuito conforme o diagrama acima.
2. Abra o arquivo `relogio_analogico.ino` na Arduino IDE (ou PlatformIO).
3. Ajuste o horário inicial na função `setup()` em `relogio.setarHorario(h, m, s);`, se desejar.
4. Faça o upload para a placa e abra o Monitor Serial em `9600` baud para acompanhar os valores.
