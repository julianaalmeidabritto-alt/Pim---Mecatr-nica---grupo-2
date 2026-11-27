#include <Servo.h>
#include <SoftwareSerial.h>

// Comunicação Bluetooth nos pinos D10 (RX) e D11 (TX)
SoftwareSerial bluetooth(10, 11);

// --- PINAGEM DE SENSOR ULTRASSÔNICO E BUZZER ---
const int PINO_TRIG   = A0;
const int PINO_ECHO   = A1;
const int PINO_BUZZER = A2;

// Limites de distância (cm) com histerese para evitar oscilação
const long DISTANCIA_LIMITE_CM = 15;
const long MARGEM_HISTERESE_CM = 5;

// --- DECLARAÇÃO DOS 8 SERVOS ---
Servo rodaAntEsq;
Servo rodaAntDir;
Servo rodaPosEsq;
Servo rodaPosDir;

Servo lancaFrontal;
Servo paFrontal;

Servo lancaTraseira;
Servo paTraseira;

// --- VARIÁVEIS DE POSIÇÃO ATUAL (Lanças e Pás) ---
int angLancaF = 90;
int angPaF    = 90;
int angLancaT = 90;
int angPaT    = 90;

// Velocidade padrão das rodas (0 a 90)
int velRodas = 60;
bool cicloRepetitivo = false;
unsigned long inicioEtapaMs = 0;
bool cicloPausado = false;
unsigned long tempoRestanteEtapa = 0;

// --- ESTADOS DO CICLO AUTOMÁTICO (SEM DELAY) ---
enum EtapaCiclo {
  CICLO_INATIVO,
  ETAPA_1_PREPARA,
  ETAPA_2_ABAIXA_LANCA,
  ETAPA_3_FECHA_PA,
  ETAPA_4_ERGUE_LANCA,
  ETAPA_5_GIRA_ROBO,
  ETAPA_6_DESPEJA,
  ETAPA_7_RETORNA_NEUTRO
};

EtapaCiclo etapaCiclo = CICLO_INATIVO;
bool alertaObstaculoAtivo = false;

// --- TEMPORIZADORES COM MILLIS() ---
unsigned long tempoUltimaLeituraUS = 0;
unsigned long tempoInicioEtapa     = 0;
unsigned long tempoUltimoBipe      = 0;
bool estadoTomBuzzer               = false;
long distanciaAtualCm              = 999;

// --- PROTÓTIPOS ---
void controlarRodas(int antEsq, int antDir, int posEsq, int posDir);
void pararRodas();
void atualizarBracos();
void executarComando(char cmd);
long lerDistanciaCm();
void atualizarSensorEAlerta(unsigned long agora);
void atualizarSomAlerta(unsigned long agora);
void atualizarCicloAutomatico(unsigned long agora);

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);

  pinMode(PINO_TRIG, OUTPUT);
  pinMode(PINO_ECHO, INPUT);
  pinMode(PINO_BUZZER, OUTPUT);
  digitalWrite(PINO_TRIG, LOW);
  noTone(PINO_BUZZER);

  // Rodas (360° contínuos)
  rodaAntEsq.attach(2);
  rodaAntDir.attach(3);
  rodaPosEsq.attach(4);
  rodaPosDir.attach(5);

  // Conjunto Frontal (180°)
  lancaFrontal.attach(6);
  paFrontal.attach(7);

  // Conjunto Traseiro (180°)
  lancaTraseira.attach(8);
  paTraseira.attach(9);

  pararRodas();
  atualizarBracos();

  Serial.println("Otto Retroescavadeira Pronto! Aguardando comandos Bluetooth...");
}

void loop() {
  unsigned long agora = millis();

  // 1. Lê distância periodicamente (a cada 80 ms) e atualiza alerta sonoro
  atualizarSensorEAlerta(agora);

  // 2. Lê comandos Bluetooth sem bloquear o loop
  if (bluetooth.available() > 0) {
    char comando = bluetooth.read();
    if (comando != '\r' && comando != '\n') {
      Serial.print("Comando recebido: ");
      Serial.println(comando);
      executarComando(comando);
    }
  }

  // 3. Lê comandos via Monitor Serial sem bloquear o loop
  if (Serial.available() > 0) {
    char comando = Serial.read();
    if (comando != '\r' && comando != '\n') {
      Serial.print("Comando recebido (Serial): ");
      Serial.println(comando);
      executarComando(comando);
    }
  }

  // 4. Executa o ciclo automático (se ativo) usando millis()
  atualizarCicloAutomatico(agora);
}

// --- LEITURA DO ULTRASSÔNICO E HISTERESE ---
long lerDistanciaCm() {
  digitalWrite(PINO_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PINO_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PINO_TRIG, LOW);

  long duracao = pulseIn(PINO_ECHO, HIGH, 30000);
  if (duracao == 0) {
    return 999;
  }
  return duracao / 58;
}

void atualizarSomAlerta(unsigned long agora) {
  if (agora - tempoUltimoBipe >= 200) {
    tempoUltimoBipe = agora;
    estadoTomBuzzer = !estadoTomBuzzer;
    if (estadoTomBuzzer) {
      tone(PINO_BUZZER, 1400);
    } else {
      noTone(PINO_BUZZER);
    }
  }
}

void atualizarSensorEAlerta(unsigned long agora) {
  if (agora - tempoUltimaLeituraUS >= 80) {
    tempoUltimaLeituraUS = agora;
    distanciaAtualCm = lerDistanciaCm();

    if (!alertaObstaculoAtivo && distanciaAtualCm < DISTANCIA_LIMITE_CM) {
      alertaObstaculoAtivo = true;
      tempoUltimoBipe = agora;
      estadoTomBuzzer = true;
      tone(PINO_BUZZER, 1400);
      pararRodas();
      Serial.println("ALERTA: Obstaculo proximo! Rodas paradas.");
    } else if (alertaObstaculoAtivo && distanciaAtualCm >= (DISTANCIA_LIMITE_CM + MARGEM_HISTERESE_CM)) {
      alertaObstaculoAtivo = false;
      estadoTomBuzzer = false;
      noTone(PINO_BUZZER);
      Serial.println("Caminho livre.");
    }
  }

  if (alertaObstaculoAtivo) {
    atualizarSomAlerta(agora);
  }
}

// --- CONTROLE INDIVIDUAL DAS 4 RODAS ---
void controlarRodas(int antEsq, int antDir, int posEsq, int posDir) {
  if (alertaObstaculoAtivo && (antEsq != 0 || antDir != 0 || posEsq != 0 || posDir != 0)) {
    antEsq = 0;
    antDir = 0;
    posEsq = 0;
    posDir = 0;
  }

  rodaAntEsq.write(constrain(90 + antEsq, 0, 180));
  rodaAntDir.write(constrain(90 - antDir, 0, 180));
  rodaPosEsq.write(constrain(90 + posEsq, 0, 180));
  rodaPosDir.write(constrain(90 - posDir, 0, 180));
}

void pararRodas() {
  rodaAntEsq.write(90);
  rodaAntDir.write(90);
  rodaPosEsq.write(90);
  rodaPosDir.write(90);
}

void atualizarBracos() {
  angLancaF = constrain(angLancaF, 0, 180);
  angPaF    = constrain(angPaF, 0, 180);
  angLancaT = constrain(angLancaT, 0, 180);
  angPaT    = constrain(angPaT, 0, 180);

  lancaFrontal.write(angLancaF);
  paFrontal.write(angPaF);
  lancaTraseira.write(angLancaT);
  paTraseira.write(angPaT);
}

// --- MAPA DE COMANDOS ---
void executarComando(char cmd) {
  switch (cmd) {
    case 'F':
      etapaCiclo = CICLO_INATIVO;
      controlarRodas(velRodas, velRodas, velRodas, velRodas);
      break;
    case 'B':
      etapaCiclo = CICLO_INATIVO;
      controlarRodas(-velRodas, -velRodas, -velRodas, -velRodas);
      break;
    case 'L':
      etapaCiclo = CICLO_INATIVO;
      controlarRodas(-velRodas, velRodas, -velRodas, velRodas);
      break;
    case 'R':
      etapaCiclo = CICLO_INATIVO;
      controlarRodas(velRodas, -velRodas, velRodas, -velRodas);
      break;
    case 'S':
      etapaCiclo = CICLO_INATIVO;
      pararRodas();
      break;
    case 'A':
      cicloRepetitivo = true;
      if (cicloPausado && etapaCiclo != CICLO_INATIVO) {
        unsigned long duracaoEtapa = 600;
        if (etapaCiclo == ETAPA_4_ERGUE_LANCA) duracaoEtapa = 800;
        else if (etapaCiclo == ETAPA_5_GIRA_ROBO) duracaoEtapa = 1000;
        else if (etapaCiclo == ETAPA_6_DESPEJA) duracaoEtapa = 800;
        else if (etapaCiclo == ETAPA_7_RETORNA_NEUTRO) duracaoEtapa = 400;

        unsigned long jaDecorrido = (duracaoEtapa > tempoRestanteEtapa) ? (duracaoEtapa - tempoRestanteEtapa) : 0;
        tempoInicioEtapa = millis() - jaDecorrido;
        cicloPausado = false;
        if (etapaCiclo == ETAPA_5_GIRA_ROBO && !alertaObstaculoAtivo) {
          controlarRodas(60, -60, 60, -60);
        }
      } else {
        etapaCiclo = ETAPA_1_PREPARA;
        tempoInicioEtapa = millis();
        inicioEtapaMs = tempoInicioEtapa;
        cicloPausado = false;
      }
      break;
    case 'p':
    case 'P':
      Serial.println("CHEGOU P (Pausado)");
      cicloRepetitivo = false;
      if (etapaCiclo != CICLO_INATIVO && !cicloPausado) {
        unsigned long agoraPausa = millis();
        unsigned long duracaoEtapa = 600;
        if (etapaCiclo == ETAPA_4_ERGUE_LANCA) duracaoEtapa = 800;
        else if (etapaCiclo == ETAPA_5_GIRA_ROBO) duracaoEtapa = 1000;
        else if (etapaCiclo == ETAPA_6_DESPEJA) duracaoEtapa = 800;
        else if (etapaCiclo == ETAPA_7_RETORNA_NEUTRO) duracaoEtapa = 400;

        unsigned long decorridoPausa = agoraPausa - tempoInicioEtapa;
        tempoRestanteEtapa = (decorridoPausa < duracaoEtapa) ? (duracaoEtapa - decorridoPausa) : 0;
        cicloPausado = true;
      }
      pararRodas();
      break;
    case '1':
      etapaCiclo = CICLO_INATIVO;
      controlarRodas(velRodas, 0, 0, 0);
      break;
    case '2':
      etapaCiclo = CICLO_INATIVO;
      controlarRodas(0, velRodas, 0, 0);
      break;
    case '3':
      etapaCiclo = CICLO_INATIVO;
      controlarRodas(0, 0, velRodas, 0);
      break;
    case '4':
      etapaCiclo = CICLO_INATIVO;
      controlarRodas(0, 0, 0, velRodas);
      break;

    case 'W':
      angLancaF += 10;
      atualizarBracos();
      break;
    case 'w':
      angLancaF -= 10;
      atualizarBracos();
      break;
    case 'U':
      angPaF += 10;
      atualizarBracos();
      break;
    case 'u':
      angPaF -= 10;
      atualizarBracos();
      break;

    case 'V':
      angLancaT += 10;
      atualizarBracos();
      break;
    case 'v':
      angLancaT -= 10;
      atualizarBracos();
      break;
    case 'X':
      angPaT += 10;
      atualizarBracos();
      break;
    case 'x':
      angPaT -= 10;
      atualizarBracos();
      break;
  }
}

// --- SEQUÊNCIA AUTOMÁTICA NÃO BLOQUEANTE (COM MILLIS) ---
void atualizarCicloAutomatico(unsigned long agora) {
  if (etapaCiclo == CICLO_INATIVO) {
    return;
  }
if (cicloPausado) {
    return;
  }
  unsigned long decorrido = agora - tempoInicioEtapa;

 switch (etapaCiclo) {
    case ETAPA_1_PREPARA:
      if (decorrido >= 1200) {
        angLancaF = 75;
        angPaF = 105;
        angLancaT = 45;
        angPaT = 90;
        atualizarBracos();
        tempoInicioEtapa = agora;
        etapaCiclo = ETAPA_2_ABAIXA_LANCA;
      }
      break;

    case ETAPA_2_ABAIXA_LANCA:
      if (decorrido >= 1200) {
        angLancaF = 50;
        angPaF = 105;
        angLancaT = 25;
        angPaT = 90;
        atualizarBracos();
        tempoInicioEtapa = agora;
        etapaCiclo = ETAPA_3_FECHA_PA;
      }
      break;

    case ETAPA_3_FECHA_PA:
      if (decorrido >= 1200) {
        angLancaF = 50;
        angPaF = 135;
        angLancaT = 25;
        angPaT = 130;
        atualizarBracos();
        tempoInicioEtapa = agora;
        etapaCiclo = ETAPA_4_ERGUE_LANCA;
      }
      break;

    case ETAPA_4_ERGUE_LANCA:
      if (decorrido >= 1500) {
        angLancaF = 85;
        angPaF = 135;
        angLancaT = 75;
        angPaT = 130;
        atualizarBracos();
        controlarRodas(60, -60, 60, -60);
        tempoInicioEtapa = agora;
        etapaCiclo = ETAPA_5_GIRA_ROBO;
      }
      break;

    case ETAPA_5_GIRA_ROBO:
      if (alertaObstaculoAtivo) {
        pararRodas();
        tempoInicioEtapa = agora;
      } else {
        controlarRodas(60, -60, 60, -60);
        if (decorrido >= 1800) {
          pararRodas();
          angPaF = 115;
          angPaT = 145;
          atualizarBracos();
          tempoInicioEtapa = agora;
          etapaCiclo = ETAPA_6_DESPEJA;
        }
      }
      break;

    case ETAPA_6_DESPEJA:
      if (decorrido >= 1500) {
        angLancaF = 90;
        angPaF = 90;
        angLancaT = 90;
        angPaT = 90;
        atualizarBracos();
        tempoInicioEtapa = agora;
        etapaCiclo = ETAPA_7_RETORNA_NEUTRO;
      }
      break;

    case ETAPA_7_RETORNA_NEUTRO:
      if (decorrido >= 1000) {
        etapaCiclo = CICLO_INATIVO;
        if (!alertaObstaculoAtivo) {
          tone(PINO_BUZZER, 1600, 120);
        }
      }
      break;

   default:
      etapaCiclo = CICLO_INATIVO;
      break;
  }
}