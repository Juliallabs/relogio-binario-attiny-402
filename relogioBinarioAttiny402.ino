
const int BOTAO_PIN = 0;
const int LED_ZERO  = 2;  // Vermelho
const int LED_UM    = 3;  // Verde


const unsigned long TEMPO_BIT   = 500;
const unsigned long TEMPO_PAUSA = 200;
const unsigned long TEMPO_ENTRE_HORA_MIN = 800;


unsigned long ultimoMinutoTick = 0;
int minutos = 0;
int horas   = 6;

int valorParaMostrar = 0;
int bitAtual = -1;

bool mostrando = false;
bool ledsAcesos = false;
bool mostrandoHoras = true;

unsigned long ultimoTempo = 0;


void mostrarBit(int bit) {
  int valor = bitRead(valorParaMostrar, bit);

  if (valor == 1) {
    digitalWrite(LED_UM, HIGH);
    digitalWrite(LED_ZERO, LOW);
  } else {
    digitalWrite(LED_UM, LOW);
    digitalWrite(LED_ZERO, HIGH);
  }
}

void apagarLeds() {
  digitalWrite(LED_UM, LOW);
  digitalWrite(LED_ZERO, LOW);
}


void setup() {
  pinMode(LED_ZERO, OUTPUT);
  pinMode(LED_UM, OUTPUT);
  pinMode(BOTAO_PIN, INPUT_PULLUP);
  apagarLeds();
}

void loop() {

  //Atualiza minutos (sem exibir segundos) 
  if (millis() - ultimoMinutoTick >= 60000) { // 1 minuto
    ultimoMinutoTick += 60000;
    minutos++;

    if (minutos >= 60) {
      minutos = 0;
      horas++;
    }

    if (horas >= 24) {
      horas = 0;
    }
  }

  if (digitalRead(BOTAO_PIN) == LOW && !mostrando) {
    mostrando = true;
    mostrandoHoras = true;
    valorParaMostrar = horas;
    bitAtual = 3;
    ledsAcesos = false;
    ultimoTempo = millis();
  }

  //Exibição
  if (mostrando) {
    unsigned long agora = millis();

    // LEDs desligados → acender
    if (!ledsAcesos && agora - ultimoTempo >= TEMPO_PAUSA) {
      mostrarBit(bitAtual);
      ledsAcesos = true;
      ultimoTempo = agora;
    }

    // LEDs ligados → apagar
    else if (ledsAcesos && agora - ultimoTempo >= TEMPO_BIT) {
      apagarLeds();
      ledsAcesos = false;
      ultimoTempo = agora;
      bitAtual--;

      // terminou os bits, sao contados de 0 a 3
      if (bitAtual < 0) {

        // mostrar MINUTOS
        if (mostrandoHoras) {
          mostrandoHoras = false;
          valorParaMostrar = minutos / 5; // minutos em blocos de 5
          bitAtual = 3;
          ultimoTempo = millis() + TEMPO_ENTRE_HORA_MIN;
        }
        else {
          mostrando = false;
        }
      }
    }
  }
}
