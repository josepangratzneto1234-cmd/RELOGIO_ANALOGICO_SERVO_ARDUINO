#include <Servo.h>

// CLASSE: RelogioAnalogico
class RelogioAnalogico {
  private:
    Servo ponteiro;                  // Objeto do tipo Servo para controlar o motor
    int pinoServo;                   // Pino de controle do servo
    int btnHora, btnMin, btnSeg;     // Pinos dos botões de modo
    int modo;                        // Modo atual: 0 = hora, 1 = minuto, 2 = segundo

    // Variáveis para ajuste de hora
    bool horarioManual = false;
    unsigned long baseMillis = 0;
    int horaBase = 0, minutoBase = 0, segundoBase = 0;

  public:
    // Construtor: define os pinos do servo e dos botões
    RelogioAnalogico(int pinoServo, int btnHora, int btnMin, int btnSeg)
      : pinoServo(pinoServo), btnHora(btnHora), btnMin(btnMin), btnSeg(btnSeg), modo(0) {}

    // Método iniciar(): configura os pinos e inicializa o servo
    void iniciar() {
      ponteiro.attach(pinoServo);
      pinMode(btnHora, INPUT_PULLUP);
      pinMode(btnMin, INPUT_PULLUP);
      pinMode(btnSeg, INPUT_PULLUP);
      Serial.begin(9600);
    }

    // Método lerBotoes(): vê qual botão foi pressionado e define o modo
    void lerBotoes() {
      if (digitalRead(btnHora) == LOW) {
        delay(100);
        if (digitalRead(btnHora) == LOW) modo = 0;
      } else if (digitalRead(btnMin) == LOW) {
        delay(100);
        if (digitalRead(btnMin) == LOW) modo = 1;
      } else if (digitalRead(btnSeg) == LOW) {
        delay(100);
        if (digitalRead(btnSeg) == LOW) modo = 2;
      }
    }

    // Método atualizarPonteiro(): faz a conversão do tempo para ângulos
    void atualizarPonteiro() {
      int h = hora();
      int m = minuto();
      int s = segundo();
      int angulo = 0;

      // Calcula o ângulo baseado no modo (espelhado de 180° para 0°)
      if (modo == 0) {
        // HORA
        angulo = 180 - map(h % 12, 0, 11, 0, 180);
      } else if (modo == 1) {
        // MINUTO
        angulo = 180 - map(m, 0, 59, 0, 180);
      } else {
        // SEGUNDO
        angulo = 180 - map(s, 0, 59, 0, 180);
      }

      ponteiro.write(angulo); // Move o servo para o ângulo calculado

      // Monitor Serial
      Serial.print("Modo: ");
      if (modo == 0) Serial.print("HORA");
      else if (modo == 1) Serial.print("MINUTO");
      else Serial.print("SEGUNDO");

      Serial.print(" | Hora: ");
      Serial.print(h);
      Serial.print(" | Minuto: ");
      Serial.print(m);
      Serial.print(" | Segundo: ");
      Serial.println(s);
    }

    // Simulação de tempo - Segundo
    int segundo() {
      if (!horarioManual) {
        return (millis() / 1000UL) % 60;
      } else {
        return (segundoBase + ((millis() - baseMillis) / 1000UL)) % 60;
      }
    }

    // Simulação de tempo - Minuto
    int minuto() {
      if (!horarioManual) {
        return (millis() / 60000UL) % 60;
      } else {
        return (minutoBase + ((millis() - baseMillis) / 60000UL)) % 60;
      }
    }

    // Simulação de tempo - Hora
    int hora() {
      if (!horarioManual) {
        return (millis() / 3600000UL) % 12;
      } else {
        return (horaBase + ((millis() - baseMillis) / 3600000UL)) % 12;
      }
    }

    // Método para setar a hora inicial manualmente
    void setarHorario(int h, int m, int s) {
      horarioManual = true;
      baseMillis = millis();
      horaBase = h % 24;
      minutoBase = m % 60;
      segundoBase = s % 60;
    }
};

// Instância do objeto RelogioAnalogico com pinos definidos
RelogioAnalogico relogio(9, 13, 12, 11); // (servoPin, btnHora, btnMin, btnSeg)

void setup() {
  relogio.iniciar();              // Inicializa pinos, servo e Serial
  relogio.setarHorario(4, 58, 30); // Define o horário inicial
}

void loop() {
  relogio.lerBotoes();        // Verifica se algum botão foi pressionado
  relogio.atualizarPonteiro(); // Atualiza o servo de acordo com o tempo
  delay(1000);                // Espera 1 segundo
}
