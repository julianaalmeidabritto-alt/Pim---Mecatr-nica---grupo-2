// VERSÃO PARA TESTE NO WOKWI (sem PCA9685 e sem Wi-Fi)
// A lógica é a mesma do código do robô. Aqui cada canal da PCA vira um servo ligado direto num GPIO:
//   canal 0 (AE)->GPIO13  1 (AD)->GPIO14  2 (PE)->GPIO16  3 (PD)->GPIO17
//   canal 4 (lança frente)->GPIO18  canal 6 (lança trás)->GPIO19
// Controle: Monitor Serial do Wokwi. Digite uma letra e Enter:
//   F B L R S = rodas | q a = lança frente +/- | e d = lança trás +/-
//   A iniciar auto | P pausar | E escavar | D despejar | N neutro | T transporte | 1 2 3 = velocidade

#include <ESP32Servo.h>


// Simula a PCA9685: cada canal vira um servo num GPIO
struct PcaSim {
  Servo sv[8];
  const int pino[8] = {13, 14, 16, 17, 18, -1, 19, -1};
  void begin() { for (int c = 0; c < 8; c++) if (pino[c] >= 0) sv[c].attach(pino[c], 500, 2400); }
  void writeMicroseconds(uint8_t c, int us) { if (pino[c] >= 0) sv[c].writeMicroseconds(us); }
} pca;

const uint8_t C_AE = 0, C_AD = 1, C_PE = 2, C_PD = 3;
const uint8_t C_ART[4] = {4, 5, 6, 7};                        // lf, pf, lt, pt
const unsigned long TIMEOUT_RODAS = 500;                      // para as rodas se o celular sumir

// Rodas em microssegundos. Se uma roda girar sozinha parada, ajuste o valor dela (ex.: 1480 ou 1520).
const int PARADO_AE = 1500, PARADO_AD = 1500, PARADO_PE = 1500, PARADO_PD = 1500;
const int VEL_AUTO = 370;                                     // velocidade das rodas no automático
const int VEL_MANUAL[3] = {150, 250, 370};                    // lenta, média, rápida
const int PASSO_BRACO[3] = {2, 4, 6};                         // graus por comando manual
uint8_t nivel = 2;                                            // começa na rápida

int ang[4] = {90, 90, 90, 90}, alvo[4] = {90, 90, 90, 90};    // lf, pf, lt, pt
int rodasEsq = 0, rodasDir = 0;                               // -1, 0, 1
bool auto_ = false;
uint8_t passo = 0;
unsigned long tPasso = 0, tSuave = 0, decorrido = 0, tRodas = 0;

// Sequências: {lançaF, páF, lançaT, conchaT, giro, duração em ms}
// A pá e a concha são fixas: as colunas delas ficam sempre em 90
struct Passo { int lf, pf, lt, pt, giro; unsigned int dur; };
const Passo ciclo[] = {                                       // automático (repete)
  { 90, 90,  90, 90,  0,  600 },   // início / neutro
  { 90, 90,  60, 90,  0, 1000 },   // desce a lança de trás
  { 90, 90,  60, 90,  1, 1200 },   // gira
  { 90, 90, 120, 90,  0, 1000 },   // levanta a lança
  { 90, 90, 140, 90,  0, 1000 },   // levanta mais para despejar
  { 90, 90,  90, 90, -1, 1200 },   // volta (desfaz o giro)
  { 90, 90,  90, 90,  0,  500 }    // aguarda
};
const Passo escavar[] = {                                     // uma vez, termina com a lança levantada
  { 90, 90,  90, 90,  0,  800 },
  { 90, 90,  60, 90,  0, 1000 },   // desce a lança
  { 90, 90,  60, 90,  0, 1200 },   // espera
  { 90, 90, 120, 90,  0, 1000 }    // levanta
};
const Passo despejar[] = {
  { 90, 90, 120, 90,  0, 1000 },
  { 90, 90, 140, 90,  0, 1000 }    // levanta ao ponto mais alto
};
const Passo neutro[]     = { {  90, 90,  90, 90, 0, 1000 } };
const Passo transporte[] = { { 120, 90, 120, 90, 0, 1500 } }; // ajuste conforme a montagem

const Passo* seq = ciclo;
uint8_t total = 7;
bool repete = true;

void rodas(int e, int d) { rodasEsq = e; rodasDir = d; }

void aplicaRodas() {
  int v = auto_ ? VEL_AUTO : VEL_MANUAL[nivel];
  pca.writeMicroseconds(C_AE, PARADO_AE + rodasEsq * v);
  pca.writeMicroseconds(C_PE, PARADO_PE + rodasEsq * v);
  pca.writeMicroseconds(C_AD, PARADO_AD - rodasDir * v);      // lado direito espelhado
  pca.writeMicroseconds(C_PD, PARADO_PD - rodasDir * v);
}

void escreveAngulo(int i) {                                   // 0..180° -> 500..2400 us
  pca.writeMicroseconds(C_ART[i], map(ang[i], 0, 180, 500, 2400));
}

void passoSuave() {                                           // 2° a cada 15 ms
  if (millis() - tSuave < 15) return;
  tSuave = millis();
  for (int i = 0; i < 4; i++) {
    if (ang[i] < alvo[i]) ang[i] = min(ang[i] + 2, alvo[i]);
    else if (ang[i] > alvo[i]) ang[i] = max(ang[i] - 2, alvo[i]);
    escreveAngulo(i);
  }
}

void aplicaPasso() {
  const Passo& p = seq[passo];
  alvo[0] = p.lf; alvo[1] = p.pf; alvo[2] = p.lt; alvo[3] = p.pt;
  rodas(p.giro, -p.giro);
}

void inicia(const Passo* s, uint8_t n, bool r) {              // começa uma sequência do primeiro passo
  seq = s; total = n; repete = r;
  passo = 0; decorrido = 0; auto_ = true;
  aplicaPasso();
  tPasso = millis();
}

void iniciaAuto() {
  if (seq != ciclo) { inicia(ciclo, 7, true); return; }
  if (auto_) return;                                          // já está rodando
  auto_ = true;
  aplicaPasso();
  tPasso = millis() - decorrido;                              // retoma de onde pausou
}

void avancaPasso() {
  if (!auto_ || millis() - tPasso < seq[passo].dur) return;
  if (passo + 1 >= total && !repete) {                        // sequência única terminou
    auto_ = false;
    rodas(0, 0);
    return;
  }
  passo = (passo + 1) % total;
  tPasso = millis();
  aplicaPasso();
}

void paraAuto() {
  if (!auto_) return;
  decorrido = millis() - tPasso;
  auto_ = false;
  rodas(0, 0);
  for (int i = 0; i < 4; i++) alvo[i] = ang[i];               // congela os braços
}

void move(int i, int delta) {
  paraAuto();
  alvo[i] = constrain(alvo[i] + delta, 0, 180);
}

void dirige(int e, int d) {
  paraAuto();
  rodas(e, d);
}

void comando(char c) {
  switch (c) {
    case 'A': iniciaAuto(); break;
    case 'P': paraAuto(); break;
    case 'S': paraAuto(); rodas(0, 0); break;
    case 'F': dirige(1, 1); break;
    case 'B': dirige(-1, -1); break;
    case 'L': dirige(-1, 1); break;
    case 'R': dirige(1, -1); break;
    case 'N': inicia(neutro, 1, false); break;
    case 'T': inicia(transporte, 1, false); break;
    case 'E': inicia(escavar, 4, false); break;
    case 'D': inicia(despejar, 2, false); break;
    case '1': nivel = 0; break;  case '2': nivel = 1; break;  case '3': nivel = 2; break;
    case 'q': move(0, PASSO_BRACO[nivel]); break;  case 'a': move(0, -PASSO_BRACO[nivel]); break;
    case 'e': move(2, PASSO_BRACO[nivel]); break;  case 'd': move(2, -PASSO_BRACO[nivel]); break;
  }
}


unsigned long tInfo = 0;

void setup() {
  Serial.begin(115200);
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  pca.begin();

  aplicaRodas();
  for (int i = 0; i < 4; i++) escreveAngulo(i);
  Serial.println("Pronto (Wokwi). Digite um comando: F B L R S q a e d A P E D N T 1 2 3");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') continue;
    comando(c); tRodas = millis();
    Serial.print("comando: "); Serial.println(c);
  }

  // segurança: no modo manual, rodas param sem comandos recentes (aqui, 3 s, para dar tempo de ver)
  if (!auto_ && (rodasEsq || rodasDir) && millis() - tRodas > 3000) rodas(0, 0);

  avancaPasso();
  aplicaRodas();
  passoSuave();

  if (millis() - tInfo > 500) {                               // mostra o estado no Serial
    tInfo = millis();
    Serial.printf("auto=%d passo=%d rodas=%d,%d | lancaF=%d lancaT=%d\n",
                  auto_, passo, rodasEsq, rodasDir, ang[0], ang[2]);
  }
}
