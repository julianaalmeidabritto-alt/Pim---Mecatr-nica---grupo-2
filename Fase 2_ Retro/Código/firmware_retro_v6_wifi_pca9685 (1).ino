// Robô Retro v2 - ESP32 + PCA9685 (8x SG90), controle por Wi-Fi
// Ligação ESP32 -> PCA9685: GPIO21=SDA, GPIO22=SCL, 3V3=VCC, GND=GND
// Fonte 5 V externa no borne V+ / GND da PCA9685 (não alimente os servos pelo ESP32)
// Pá e concha são fixas (canais 5 e 7 podem ficar vazios); só as lanças se movem (4 e 6)
// Canais da PCA9685:
//   Rodas (360°): 0 (AE), 1 (AD), 2 (PE), 3 (PD)
//   Braço/Pá (180°): 4 (lançaF), 5 (paF), 6 (lançaT), 7 (paT)
// Uso: conecte o celular na rede "Robo_Retro" (senha retro1234) e abra http://192.168.4.1
// Bibliotecas: "Adafruit PWM Servo Driver Library" (instalar); WiFi, WebServer e Wire vêm com o ESP32

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

const char* SSID = "Robo_Retro";
const char* SENHA = "retro1234";                              // mínimo 8 caracteres

WebServer server(80);
Adafruit_PWMServoDriver pca(0x40);

const uint8_t C_AE = 0, C_AD = 1, C_PE = 2, C_PD = 3;
const uint8_t C_ART[4] = {4, 5, 6, 7};                        // lf, pf, lt, pt
const unsigned long TIMEOUT_RODAS = 500;                      // para as rodas se o celular sumir

// Rodas em microssegundos. Se uma roda girar sozinha parada, ajuste o valor dela (ex.: 1480 ou 1520).
const int PARADO_AE = 1500, PARADO_AD = 1500, PARADO_PE = 1500, PARADO_PD = 1500;
const int VEL_AUTO = 370;                                     // velocidade das rodas no automático
const int VEL_MANUAL[3] = {150, 250, 370};                    // lenta, média, rápida
const int PASSO_BRACO[3] = {2, 4, 6};                         // graus por comando manual
uint8_t nivel = 2;                                            // começa na rápida

// Inverte o sentido de uma lança se ela estiver montada ao contrário (true = inverte).
// Ordem: lança da frente, pá da frente, lança de trás, concha de trás.
const bool INVERTE[4] = {false, false, true, false};

int ang[4] = {90, 90, 90, 90}, alvo[4] = {90, 90, 90, 90};    // lf, pf, lt, pt
int rodasEsq = 0, rodasDir = 0;                               // -1, 0, 1
bool auto_ = false;
int lancaAuto = 2;                                            // lança que faz o ciclo automático: 0 = frente, 2 = trás
uint8_t passo = 0;
unsigned long tPasso = 0, tSuave = 0, decorrido = 0, tRodas = 0;

// Sequências: {lançaF, páF, lançaT, conchaT, giro, duração em ms}
// A pá e a concha são fixas: as colunas delas ficam sempre em 90
struct Passo { int lf, pf, lt, pt, giro; unsigned int dur; };
const Passo ciclo[] = {                                       // automático (repete)
  {  90, 90,  90, 90,  0,  600 },   // início / neutro
  {  60, 90,  60, 90,  0, 1000 },   // desce (escava)
  { 120, 90, 120, 90,  0, 1000 },   // levanta (parado)
  { 120, 90, 120, 90,  1, 1200 },   // gira com a lança levantada
  { 140, 90, 140, 90,  0, 1000 },   // levanta mais e despeja (parado)
  { 140, 90, 140, 90, -1, 1200 },   // gira de volta com a lança levantada
  {  90, 90,  90, 90,  0, 1000 }    // abaixa para o neutro (parado)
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

int ultimo[4] = {-1, -1, -1, -1};                             // evita reescrever o mesmo valor toda hora

// dir == 0: desliga a saída (sem pulso = servo de rotação contínua parado, sem depender do ajuste fino)
void roda(uint8_t i, uint8_t canal, int base, int dir, int v) {
  int us = dir == 0 ? 0 : base + dir * v;
  if (us == ultimo[i]) return;
  ultimo[i] = us;
  if (dir == 0) pca.setPWM(canal, 0, 4096);
  else pca.writeMicroseconds(canal, us);
}

void aplicaRodas() {
  int v = auto_ ? VEL_AUTO : VEL_MANUAL[nivel];
  roda(0, C_AE, PARADO_AE,  rodasEsq, v);
  roda(1, C_PE, PARADO_PE,  rodasEsq, v);
  roda(2, C_AD, PARADO_AD, -rodasDir, v);                     // lado direito espelhado
  roda(3, C_PD, PARADO_PD, -rodasDir, v);
}

void escreveAngulo(int i) {                                   // 0..180° -> 500..2400 us
  int a = INVERTE[i] ? 180 - ang[i] : ang[i];                 // 90° continua no meio
  pca.writeMicroseconds(C_ART[i], map(a, 0, 180, 500, 2400));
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
  if (seq == ciclo) {                                         // no ciclo, só a lança escolhida se move
    if (lancaAuto == 0) alvo[0] = p.lf; else alvo[2] = p.lt;  // a outra fica onde está
  } else {
    alvo[0] = p.lf; alvo[2] = p.lt;
  }
  alvo[1] = p.pf; alvo[3] = p.pt;
  rodas(p.giro, -p.giro);
}

void escolheAuto(int i) {                                     // i: 0 = frente, 2 = trás
  int outra = (i == 0) ? 2 : 0;
  lancaAuto = i;
  alvo[outra] = ang[outra];                                   // a lança que saiu do ciclo para onde está
  if (auto_ && seq == ciclo) aplicaPasso();                   // a nova entra no passo atual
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
    case 'H': escolheAuto(0); break;                          // automático com a lança da frente
    case 'J': escolheAuto(2); break;                          // automático com a lança de trás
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

const char PAGINA[] PROGMEM = R"HTML(
<!DOCTYPE html><html lang="pt-BR"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>Controle Retro</title>
<style>
*{box-sizing:border-box}
body{font-family:system-ui,sans-serif;background:#1c1d20;color:#eee;margin:0;padding:10px;user-select:none;-webkit-user-select:none;-webkit-touch-callout:none}
header{display:flex;justify-content:space-between;align-items:center;max-width:900px;margin:0 auto 10px}
h1{font-size:18px;margin:0;color:#fc0}
#st{font-size:13px;color:#aaa}
main{display:grid;gap:10px;max-width:900px;margin:auto}
@media (orientation:landscape){main{grid-template-columns:1fr 1.2fr}}
section{background:#2a2c31;border-radius:14px;padding:10px}
h2{font-size:13px;margin:0 0 8px;color:#bbb;text-align:center;font-weight:600}
.dir{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.par{display:grid;grid-template-columns:repeat(2,1fr);gap:8px}
.arm{display:grid;gap:10px;align-content:start}
button{font:600 15px system-ui,sans-serif;min-height:54px;border:0;border-radius:12px;background:#fc0;color:#111;touch-action:none;width:100%}
button.on{filter:brightness(.7);transform:scale(.96)}
.dir button{min-height:68px;font-size:24px}
.stop{background:#e5484d;color:#fff}
.go{background:#3fb968}
.tr{background:#ff9f1c}
.col{display:grid;gap:8px}
.auto{margin-top:10px}
.extra{grid-column:1/-1;display:grid;gap:10px}
@media (orientation:landscape){.extra{grid-template-columns:1.4fr 1fr}}
.acao{display:grid;grid-template-columns:repeat(2,1fr);gap:8px}
.acao button{background:#4ea8ff}
.vel{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.vel button{background:#4a4d55;color:#eee}
.vel button.sel{background:#eee;color:#111}
.ls button{background:#4a4d55;color:#eee}
.ls button.sel{background:#eee;color:#111}
.tela{grid-column:1/-1;position:sticky;top:0;z-index:1;box-shadow:0 6px 12px #1c1d20}
.tela svg{display:block;width:100%;height:clamp(130px,26vh,230px)}
</style></head><body>
<header><h1>Retroescavadeira</h1><span id="st">aguardando</span></header>
<main>
<section class="tela">
<svg viewBox="0 0 440 190" role="img" aria-label="Desenho da retroescavadeira">
 <line x1="0" y1="172" x2="440" y2="172" stroke="#777" stroke-width="3"/>
 <line id="chao" x1="0" y1="181" x2="440" y2="181" stroke="#555" stroke-width="4" stroke-dasharray="14 18"/>
 <text x="62" y="18" fill="#999" font-size="12" text-anchor="middle">TRÁS</text>
 <text x="300" y="18" fill="#999" font-size="12" text-anchor="middle">FRENTE</text>
 <g stroke="#ff9f1c" stroke-width="11" stroke-linecap="round" transform="translate(122,116)">
  <g id="lt"><line x2="-68" y2="0"/>
   <g id="cotovelo"><line x2="0" y2="40"/>
    <g id="pt"><path d="M0 0 L-26 10" fill="none" stroke-width="7"/><circle cx="-22" cy="14" r="13" fill="#ffb84d" stroke-width="3"/></g>
   </g></g></g>
 <g fill="#fc0"><path d="M108 122 H296 V150 H108 Z"/><rect x="140" y="104" width="34" height="18" opacity=".75"/><rect x="232" y="106" width="30" height="16" opacity=".75"/><rect x="276" y="100" width="28" height="22"/></g>
 <path d="M172 122 V66 H244 V122 M208 66 V122" fill="none" stroke="#fc0" stroke-width="6"/>
 <g stroke="#e0b400" stroke-width="10" stroke-linecap="round" transform="translate(262,112)">
  <g id="lf"><line x2="66" y2="0"/>
   <g transform="translate(66,0)"><g id="pf"><path d="M0 -6 L8 12 L32 14" fill="none" stroke-width="6" stroke-linejoin="round"/><circle cx="6" cy="8" r="12" fill="#fc0" stroke-width="3"/></g></g>
  </g></g>
 <g fill="#111" stroke="#888" stroke-width="4">
  <g transform="translate(132,142)"><g class="roda"><circle r="28" stroke-width="7" stroke-dasharray="6 3"/><circle r="7"/><path d="M-24 0H24M0 -24V24"/></g></g>
  <g transform="translate(270,142)"><g class="roda"><circle r="28" stroke-width="7" stroke-dasharray="6 3"/><circle r="7"/><path d="M-24 0H24M0 -24V24"/></g></g>
 </g>
 <text x="405" y="18" fill="#999" font-size="12" text-anchor="middle">DE CIMA</text>
 <circle cx="405" cy="55" r="29" fill="none" stroke="#555"/>
 <g transform="translate(405,55)"><g id="topo"><rect x="-10" y="-15" width="20" height="30" rx="3" fill="#fc0"/><path d="M0 -26 L8 -16 H-8 Z" fill="#fff"/></g></g>
</svg>
</section>
<section>
<h2>Rodas</h2>
<div class="dir">
<span></span><button data-c="F" data-h="S" data-k="ArrowUp" aria-label="Frente">▲</button><span></span>
<button data-c="L" data-h="S" data-k="ArrowLeft" aria-label="Girar à esquerda">◀</button>
<button data-c="S" data-k=" " class="stop">PARAR</button>
<button data-c="R" data-h="S" data-k="ArrowRight" aria-label="Girar à direita">▶</button>
<span></span><button data-c="B" data-h="S" data-k="ArrowDown" aria-label="Ré">▼</button><span></span>
</div>
<div class="par auto">
<button data-c="A" data-k="Enter" class="go">Iniciar automático</button>
<button data-c="P" data-k="p" class="stop">Pausar</button>
</div>
<h2 style="margin-top:10px">Lança no automático</h2>
<div class="par ls">
<button data-c="H" data-k="4">Frente</button>
<button data-c="J" data-k="5" class="sel">Trás</button>
</div>
</section>
<div class="arm">
<section class="col"><h2>Lança da frente</h2>
<button data-c="q" data-h data-k="q">Lança +</button>
<button data-c="a" data-h data-k="a">Lança −</button>
</section>
<section class="col"><h2>Lança de trás</h2>
<button data-c="e" data-h data-k="e" class="tr">Lança +</button>
<button data-c="d" data-h data-k="d" class="tr">Lança −</button>
</section>
</div>
<div class="extra">
<section><h2>Ações prontas</h2>
<div class="acao">
<button data-c="E" data-k="x">Escavar</button>
<button data-c="D" data-k="z">Despejar</button>
<button data-c="N" data-k="n">Posição neutra</button>
<button data-c="T" data-k="t">Transporte</button>
</div></section>
<section><h2>Velocidade (manual)</h2>
<div class="vel">
<button data-c="1" data-k="1">Lenta</button>
<button data-c="2" data-k="2">Média</button>
<button data-c="3" data-k="3" class="sel">Rápida</button>
</div></section>
</div>
</main>
<script>
const BASE = location.hostname === '192.168.4.1' ? '' : 'http://192.168.4.1';
const st = document.getElementById('st');
const env = c => {
  if (!real()) simula(c);
  fetch(BASE + '/cmd?c=' + c, {mode: 'no-cors', cache: 'no-store'}).catch(() => {});
};

/* ---- desenho: usa o estado do robô; sem robô, simula as mesmas regras do ESP32 ---- */
let ang = [90,90,90,90], alvo = [90,90,90,90], e = 0, d = 0, nivel = 2;
let ultimoEstado = -1e9;
const real = () => performance.now() - ultimoEstado < 1000;
const SEQ = {
  A: [[90,90,90,90,0,600],[60,90,60,90,0,1000],[120,90,120,90,0,1000],[120,90,120,90,1,1200],
      [140,90,140,90,0,1000],[140,90,140,90,-1,1200],[90,90,90,90,0,1000]],
  E: [[90,90,90,90,0,800],[90,90,60,90,0,1000],[90,90,60,90,0,1200],[90,90,120,90,0,1000]],
  D: [[90,90,120,90,0,1000],[90,90,140,90,0,1000]],
  N: [[90,90,90,90,0,1000]],
  T: [[120,90,120,90,0,1500]]
};
let seq = 'A', passo = 0, auto = false, resta = null, lancaAuto = 2;

function aplica() {
  const p = SEQ[seq][passo];
  const n = p.slice(0, 4);
  if (seq === 'A') { const o = lancaAuto === 0 ? 2 : 0; n[o] = alvo[o]; }   // no ciclo só a lança escolhida se move
  alvo = n; e = p[4]; d = -p[4];
  resta = p[5];
}
function pausa() {
  if (!auto) return;
  auto = false; e = d = 0; alvo = [...ang];
}
function simula(c) {
  if (SEQ[c]) {
    if (c === 'A' && seq === 'A' && resta !== null) {      // retoma
      if (auto) return;
      const r = resta; aplica(); resta = r;
    } else { seq = c; passo = 0; aplica(); }
    auto = true;
    return;
  }
  if (c === 'H' || c === 'J') {
    lancaAuto = c === 'H' ? 0 : 2;
    const o = lancaAuto === 0 ? 2 : 0; alvo[o] = ang[o];
    if (auto && seq === 'A') { const r = resta; aplica(); resta = r; }
    return;
  }
  const rodas = {F:[1,1], B:[-1,-1], L:[-1,1], R:[1,-1], S:[0,0]}[c];
  if (rodas) { pausa(); [e, d] = rodas; return; }
  if (c === 'P') return pausa();
  if ('123'.includes(c)) { nivel = c - 1; return; }
  const i = 'qawsedrf'.indexOf(c);
  if (i >= 0) {
    pausa();
    const j = i >> 1, delta = (i % 2 ? -1 : 1) * [2,4,6][nivel];
    alvo[j] = Math.max(0, Math.min(180, alvo[j] + delta));
  }
}

function marca(i) {
  lancaAuto = i;
  document.querySelectorAll('.ls button').forEach(b => b.classList.toggle('sel', b.dataset.c === (i === 0 ? 'H' : 'J')));
}
async function lerRobo() {
  try {
    const r = await fetch(BASE + '/estado', {cache: 'no-store', signal: AbortSignal.timeout(800)});
    const s = await r.json();
    ang = s.ang; alvo = [...s.ang]; e = s.e; d = s.d;
    auto = false; resta = null;
    if (s.sel !== undefined) marca(s.sel);
    ultimoEstado = performance.now();
  } catch (_) {}
  st.textContent = real() ? 'conectado ao robô' : 'simulação (sem robô)';
  setTimeout(lerRobo, real() ? 150 : 1500);
}

const $ = id => document.getElementById(id);
const gira = (id, a) => $(id).setAttribute('transform', 'rotate(' + a + ')');
let antes = performance.now(), roda = 0, chao = 0, rumo = 0;

function quadro(agora) {
  const dt = Math.min(agora - antes, 50); antes = agora;
  if (!real()) {
    for (let i = 0; i < 4; i++) {
      const m = dt * 2 / 15;
      ang[i] += Math.max(-m, Math.min(m, alvo[i] - ang[i]));
    }
    if (auto && (resta -= dt) <= 0) {
      if (passo + 1 >= SEQ[seq].length && seq !== 'A') { auto = false; e = d = 0; resta = null; }
      else { passo = (passo + 1) % SEQ[seq].length; aplica(); }
    }
  }
  const v = [0.4, 0.7, 1][nivel] * dt;
  roda += d * v * 0.25;
  chao += (e + d) / 2 * v * 0.09;
  rumo += (e - d) / 2 * v * 0.09;

  const [lf, pf, lt, pt] = ang;
  const a = 45 + (lt - 90);                 // lança de trás
  gira('lt', a);
  $('cotovelo').setAttribute('transform', 'translate(-68,0) rotate(' + -a + ')');
  gira('pt', pt - 90);                      // concha
  const b = 12 - (lf - 90);                 // lança da frente
  gira('lf', b);
  gira('pf', -b - (pf - 90) * 0.7);         // pá
  document.querySelectorAll('.roda').forEach(r => r.setAttribute('transform', 'rotate(' + roda + ')'));
  $('chao').style.strokeDashoffset = chao;
  gira('topo', rumo);
  requestAnimationFrame(quadro);
}
requestAnimationFrame(quadro);
lerRobo();
const ativos = new Map();

function aperta(b) {
  if (ativos.has(b)) return;
  b.classList.add('on');
  const g = b.closest('.vel, .ls');
  if (g) g.querySelectorAll('button').forEach(v => v.classList.toggle('sel', v === b));
  env(b.dataset.c);
  ativos.set(b, b.dataset.h === undefined ? null : setInterval(() => env(b.dataset.c), 150));
}
function solta(b) {
  if (!ativos.has(b)) return;
  clearInterval(ativos.get(b));
  ativos.delete(b);
  b.classList.remove('on');
  if (b.dataset.h) env(b.dataset.h);
}
const botoes = [...document.querySelectorAll('button')];
botoes.forEach(b => {
  b.onpointerdown = e => { b.setPointerCapture(e.pointerId); aperta(b); };
  b.onpointerup = b.onpointercancel = b.onlostpointercapture = () => solta(b);
  b.oncontextmenu = e => e.preventDefault();
});
const tecla = e => botoes.find(b => b.dataset.k.toLowerCase() === e.key.toLowerCase());
onkeydown = e => { const b = tecla(e); if (b) { e.preventDefault(); aperta(b); } };
onkeyup = e => { const b = tecla(e); if (b) solta(b); };
onblur = () => botoes.forEach(solta);
env('3'); // sincroniza a velocidade ao abrir
</script></body></html>
)HTML";

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  pca.begin();
  pca.setOscillatorFrequency(27000000);
  pca.setPWMFreq(50);
  delay(10);

  aplicaRodas();
  for (int i = 0; i < 4; i++) escreveAngulo(i);

  WiFi.softAP(SSID, SENHA);
  server.on("/", []() { server.send_P(200, "text/html", PAGINA); });
  server.on("/cmd", []() {
    String c = server.arg("c");
    if (c.length() == 1) {
      comando(c[0]);
      tRodas = millis();
    }
    server.send(200, "text/plain", "ok");
  });
  server.on("/estado", []() {                                // usado pelo desenho na tela
    char j[112];
    snprintf(j, sizeof(j), "{\"ang\":[%d,%d,%d,%d],\"e\":%d,\"d\":%d,\"sel\":%d}",
             ang[0], ang[1], ang[2], ang[3], rodasEsq, rodasDir, lancaAuto);
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", j);
  });
  server.begin();

  Serial.print("Pronto. Abra http://");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();
  while (Serial.available()) { comando(Serial.read()); tRodas = millis(); }

  // segurança: no modo manual, rodas param sem comandos recentes
  if (!auto_ && (rodasEsq || rodasDir) && millis() - tRodas > TIMEOUT_RODAS) rodas(0, 0);

  avancaPasso();

  aplicaRodas();
  passoSuave();
}
