# PIM Mecatrônica - Grupo 2

Projeto Integrado Multidisciplinar com o robô bípede Otto DIY e prototipagem de retroescavadeira articulada.  
**Disciplina:** Informática Aplicada | **Docente:** Prof. Dr. Robson Marinho da Silva | **Instituição:** UNEB — Engenharia Civil

## 👥 Integrantes
- Juliana Almeida
- Luan Pereira
- Marcelo Custódio

---

## 📑 Índice
- [Fase 1: Robô Otto DIY](#-fase-1-montagem-programação-e-modelagem-do-otto)
- [Fase 2: Retroescavadeira 4-DoF](#-fase-2-proposta-do-projeto-mecatrônico-retroescavadeira)
- [Modelagem com Redes de Petri](#-modelagem-com-redes-de-petri--projeto-retroescavadeira)
  - [Etapa 1: HPSim e Python](#etapa-1-rede-de-petri-lugar-transição-e-álgebra-linear-hpsim--python)
  - [Etapa 2: CPN Tools](#etapa-2-rede-de-petri-colorida-cpn-tools)

---

## 🗂️ Estrutura do Repositório

```text
Pim---Mecatronica---grupo-2/
├── README.md
│
├── Fase-1_Otto/                         # Robô bípede Otto DIY
│   ├── codigo/
│   │   └── OttoS_BLE.ino                # Firmware (Arduino Nano + Bluetooth)
│   ├── relatorios/                      # Relatórios AV1_P1 a AV1_P4
│   └── redes-de-petri/
│       ├── danca/                       # Valsa do Otto (HPSim)
│       └── aplicacao-engenharia/        # Sistema de Vigilância Otto
│
└── Fase-2_Retroescavadeira/             # Retroescavadeira 4-DoF
    ├── documentos/                      # Proposta, Arquitetura, Viabilidade e Relatório de Redes de Petri (PDF)
    ├── codigo-python/                   # rede_petri.py + saída da simulação
    ├── redes-de-petri/                  # Modelos HPSim (.hps) e CPN Tools (.cpn)
    ├── modelagem-3d/                    # Fusion 360: .dwg, .obj e stl/ (peças para impressão 3D)
    ├── wokwi-arduino-nano/              # Simulação com Arduino Nano (8 servos, HC-SR04, buzzer, Bluetooth)
    │   ├── retroescavadeira.ino
    │   ├── diagram.json
    │   ├── wokwi.toml
    │   └── videos/
    └── wokwi-esp32/                     # Simulação com ESP32 (6 servos, controle pelo Monitor Serial)
        ├── sketch.ino
        ├── diagram.json
        ├── libraries.txt
        └── captura-simulacao.png
```

---

## 🤖 Fase 1: Montagem, programação e modelagem do Otto

Montagem do robô Otto DIY com Arduino Nano, shield de expansão, 4 servomotores SG90, sensor ultrassônico HC-SR04 e buzzer, com estrutura impressa em 3D.

### Estrutura de Arquivos (`Fase-1_Otto/`)
- `Fase-1_Otto/relatorios/`: relatórios técnicos `AV1_P1` a `AV1_P4` (montagem, ligações, calibração e testes, modelagem da dança).
- `Fase-1_Otto/codigo/`: código `OttoS_BLE.ino` gravado no robô (Arduino Nano), com controle por Bluetooth e três funções novas: valsa (Rede de Petri), corrida de obstáculos e inspetor com sensor ultrassônico (estados, alerta sonoro e botão virtual por proximidade).
- `Fase-1_Otto/redes-de-petri/danca/`: Rede de Petri da *"Valsa do Otto"* (arquivo HPSim).
- `Fase-1_Otto/redes-de-petri/aplicacao-engenharia/`: Rede de Petri do *Sistema de Vigilância Otto* (mapeamento, vigilância e alerta).

### Vídeos dos Testes
- [Vídeo 1 — Teste de movimentação e sensores](https://drive.google.com/file/d/1ZWeRxMEs-itds_s8hMKcQkS-vprJxjhR/view)
- [Vídeo 2 — Execução das rotinas e modos de operação](https://drive.google.com/file/d/1HO5cToMnC6fx4-v974Nx6B1jUZ8hcoKo/view)

---

## 🚜 Fase 2: Proposta do Projeto Mecatrônico (Retroescavadeira)

### 📋 Visão Geral da Fase 2

Este repositório contém a documentação técnica da **Fase 2 do Projeto de Prototipagem para Inovação Mecatrônica (PIM - AV2_P1)**.

O projeto consiste na concepção e no detalhamento de uma **Retroescavadeira Mecatrônica Articulada de 4 Graus de Liberdade (4-DoF)**, voltada à automação, à precisão geométrica e à redução de riscos operacionais na Engenharia Civil. Todas as peças estruturais serão novas, projetadas e impressas em 3D no **INOVAMECH**.

**Ciclo de operação:** recebe a ordem de coleta, coleta o material, leva ao local de descarga, deposita e aguarda a próxima ordem.

---

### 📑 Estrutura da Documentação (`Fase-2_Retroescavadeira/documentos/`)

| Arquivo | Tópico | Descrição do conteúdo |
| :--- | :--- | :--- |
| 📄 `Proposta do Projeto (Tópico 2) (1).pdf` | **2. Proposta do Projeto** | Problema na Engenharia Civil, objetivos, solução mecânica (PLA, tirantes de aço inox Ø1,5 mm, juntas, giro da torre e caçamba em V), modelagem preliminar no Fusion 360 e funcionalidades esperadas. |
| 📄 `Arquitetura Mecatrônica do Sistema (Tópico 3)...pdf` | **3. Arquitetura Mecatrônica** | Componentes e materiais (Arduino Nano, servos MG995/SG90, sensor HC-SR04, eixos M3 e buchas de latão), diagrama de blocos e integração entre mecânica, eletrônica, controle e segurança. |
| 🔷 `Rede_Petri_Retro.hps` | **4. Modelagem inicial** | Rede de Petri do ciclo da retroescavadeira (arquivo HPSim na pasta `redes-de-petri`). O diagrama funcional encontra-se detalhado no tópico 3. |
| 📄 `Viabilidade do Projeto (Tópico 5).pdf` | **5. Viabilidade do Projeto** | Justificativa dos materiais (PLA, aço inox M3, servos MG995/SG90, Arduino), recursos disponíveis no INOVAMECH, tempo estimado de impressão 3D (18 a 22 horas), ciclo PIM de execução e ações preventivas (capacitores de 470 µF e lubrificação com PTFE). |

---

### 🛠️ Tecnologias e Ferramentas Utilizadas

- **CAD / Prototipagem:** Autodesk Fusion 360
- **Manufatura Aditiva:** Impressão 3D FDM (PLA)
- **Controle e Processamento:** Arduino Nano (C/C++, `Servo.h`) e ESP32 (C/C++, `ESP32Servo.h`)
- **Atuadores e Sensores:** Servomotores MG995 e SG90, sensor ultrassônico HC-SR04
- **Modelagem e Simulação:** HPSim, CPN Tools e Python (NumPy)

---

## 📐 Modelagem com Redes de Petri — Projeto Retroescavadeira

Documentação técnica das modelagens, formulação matricial e simulações computacionais desenvolvidas para o ciclo operacional do braço mecânico articulado (retroescavadeira).

### Estrutura de Arquivos (`Fase-2_Retroescavadeira/`)
- 📄 `Fase-2_Retroescavadeira/documentos/Relatório Técnico - Redes de Petri.pdf` — Relatório técnico completo contendo a formulação matemática, modelagem no HPSim, simulação em Python e modelagem de alto nível no CPN Tools.
- 🐍 `Fase-2_Retroescavadeira/codigo-python/rede_petri.py` — Script em Python (NumPy) para cálculo das matrizes e simulação da evolução das marcações (`M0` a `M5`).
- 🖼️ `Fase-2_Retroescavadeira/codigo-python/rede_petri_saida.png` — Captura da saída de execução no terminal validando as matrizes `Pre`, `Post`, `C` e a evolução das marcações.
- 🔷 `Fase-2_Retroescavadeira/redes-de-petri/Rede_Petri_Retro.hps` — Modelagem da Rede de Petri Lugar-Transição no software **HPSim**.
- 🎨 `Fase-2_Retroescavadeira/redes-de-petri/Rede_Petri_Escavadeira_Final_colorida.cpn` — Modelagem da Rede de Petri Colorida no software **CPN Tools**.

---

### Etapa 1: Rede de Petri Lugar-Transição e Álgebra Linear (HPSim + Python)

Rede composta por **6 lugares** (`P1` a `P6`) e **5 transições** (`T1` a `T5`) representando o ciclo contínuo e reversível da retroescavadeira (livre de *deadlocks*):
- **Lugares:** `P1_Início`, `P2_Pós_Braço`, `P3_Escavar`, `P4_Girar Torre`, `P5_Despejar`, `P6_FIM`.
- **Transições:** `T1_Posicionar`, `T2_Transição(Decisão)` (paralelismo), `T3_Sincronização`, `T4_Finalizar`, `T5_Aguardando` (retorno cíclico).

#### Matrizes de Entrada (`Pre`), Saída (`Post`) e Incidência (`C = Post - Pre`)

| Lugar | `Pre` (`T1` ... `T5`) | `Post` (`T1` ... `T5`) | `C = Post - Pre` (`T1` ... `T5`) |
| :--- | :---: | :---: | :---: |
| **P1 (Início)** | `[1, 0, 0, 0, 0]` | `[0, 0, 0, 0, 1]` | `[-1,  0,  0,  0,  1]` |
| **P2 (Pós_Braço)** | `[0, 1, 0, 0, 0]` | `[1, 0, 0, 0, 0]` | `[ 1, -1,  0,  0,  0]` |
| **P3 (Escavar)** | `[0, 0, 1, 0, 0]` | `[0, 1, 0, 0, 0]` | `[ 0,  1, -1,  0,  0]` |
| **P4 (Girar Torre)** | `[0, 0, 1, 0, 0]` | `[0, 1, 0, 0, 0]` | `[ 0,  1, -1,  0,  0]` |
| **P5 (Despejar)** | `[0, 0, 0, 1, 0]` | `[0, 0, 1, 0, 0]` | `[ 0,  0,  1, -1,  0]` |
| **P6 (FIM)** | `[0, 0, 0, 0, 1]` | `[0, 0, 0, 1, 0]` | `[ 0,  0,  0,  1, -1]` |

#### Evolução das Marcações (`M_k = M_{k-1} + C * sigma_k`)
- **M<sub>0</sub>:** `[1, 0, 0, 0, 0, 0]` — Habilitada: `['T1']`
- **M<sub>1</sub> (após T1):** `[0, 1, 0, 0, 0, 0]` — Habilitada: `['T2']`
- **M<sub>2</sub> (após T2):** `[0, 0, 1, 1, 0, 0]` — Habilitada: `['T3']` *(execução paralela em P3 e P4)*
- **M<sub>3</sub> (após T3):** `[0, 0, 0, 0, 1, 0]` — Habilitada: `['T4']` *(sincronização concluída)*
- **M<sub>4</sub> (após T4):** `[0, 0, 0, 0, 0, 1]` — Habilitada: `['T5']`
- **M<sub>5</sub> (após T5):** `[1, 0, 0, 0, 0, 0]` — Habilitada: `['T1']` *(retorno cíclico à marcação inicial)*

#### Execução e Validação em Python

```bash
pip install numpy
python Fase-2_Retroescavadeira/codigo-python/rede_petri.py
```

<details>
<summary><strong>📄 Ver código-fonte completo de <code>rede_petri.py</code></strong></summary>

```python
import numpy as np

LUGARES = ["P1", "P2", "P3", "P4", "P5", "P6"]
TRANSICOES = ["T1", "T2", "T3", "T4", "T5"]

# Pre: o que cada transição consome (linhas = lugares, colunas = transições)
Pre = np.array([
    [1, 0, 0, 0, 0],
    [0, 1, 0, 0, 0],
    [0, 0, 1, 0, 0],
    [0, 0, 1, 0, 0],
    [0, 0, 0, 1, 0],
    [0, 0, 0, 0, 1]
])

# Post: o que cada transição produz
Post = np.array([
    [0, 0, 0, 0, 1],
    [1, 0, 0, 0, 0],
    [0, 1, 0, 0, 0],
    [0, 1, 0, 0, 0],
    [0, 0, 1, 0, 0],
    [0, 0, 0, 1, 0]
])

# Matriz de incidência
C = Post - Pre

# Marcação inicial: 1 ficha em P1
M = np.array([[1], [0], [0], [0], [0], [0]])

print("Matriz Pre:\n", Pre)
print("Matriz Post:\n", Post)
print("Matriz de incidência C:\n", C)
print("M0:", M.ravel().tolist())


def habilitadas(M):
    return [t for j, t in enumerate(TRANSICOES) if np.all(M >= Pre[:, j:j+1])]


print("Habilitadas em M0:", habilitadas(M))

# Simulação de um ciclo completo
for k, t in enumerate(["T1", "T2", "T3", "T4", "T5"], start=1):
    j = TRANSICOES.index(t)
    if not np.all(M >= Pre[:, j:j+1]):
        raise ValueError(f"{t} não está habilitada")
    sigma = np.zeros((5, 1), dtype=int)
    sigma[j, 0] = 1
    M = M + C @ sigma
    print(f"M{k} após {t}:", M.ravel().tolist(), "| habilitadas:", habilitadas(M))
```

</details>

#### Saída da Simulação Computacional

![Saída da execução do script rede_petri.py](Fase-2_Retroescavadeira/codigo-python/rede_petri_saida.png)

---

### Etapa 2: Rede de Petri Colorida (CPN Tools)

Modelagem de alto nível com rastreamento de atuadores, etapas intermediárias de comutação (`B>D Troca Atuador` e `C>D Troca Atuador`) e temporização das operações.

#### Declarações Globais (CPN ML)

```sml
(* Colorsets *)
colset ETAPA = with INICIO | POS_BRACO | ESCAVAR | GIRAR_TORRE | DESPEJAR | FIM;
colset ATU = with NSA | CIL_LANCA | CIL_BRACO | CIL_CONCHA | MOTOR_GIRO;
colset LISTA_ATU = list ATU;
colset RETRO_OP = product STRING * ETAPA * LISTA_ATU * INT * INT;

(* Variáveis *)
var id : STRING;
var etapa : ETAPA;
var atu_list : LISTA_ATU;
var dur, t, durE, tE, durG, tG : INT;

(* Função de Sincronização *)
fun maxTime(tE, durE, tG, durG) = Int.max(tE + durE, tG + durG);
```

#### Fluxo Temporal da Ficha (`"C1"`)

1. **Início (`INICIO`):**
   - Marcação inicial: `1` `("C1", INICIO, [NSA], 0, 0)`
2. **Transição `A` — Posicionamento (`A: POS_BRAÇO`):**
   - Saída: `("C1", POS_BRACO, [CIL_LANCA, CIL_BRACO], 3, 0)` *(duração: 3 u.t. a partir de t = 0)*
3. **Transição `>B>C` — Execução Paralela (`B` e `C`):**
   - **B (`B: ESCAVAR`):** `("C1", ESCAVAR, [CIL_BRACO, CIL_CONCHA], 5, 3)` *(duração: 5 u.t., término em t = 8 u.t.)*
   - **C (`C: GIRAR TORRE`):** `("C1", GIRAR_TORRE, [MOTOR_GIRO], 4, 3)` *(duração: 4 u.t., término em t = 7 u.t.)*
4. **Transições `B>D` e `C>D` — Troca de Atuadores:**
   - **Lugar `B>D Troca Atuador`:** `("C1", ESCAVAR, [CIL_CONCHA], 5, 3)`
   - **Lugar `C>D Troca Atuador`:** `("C1", GIRAR_TORRE, [CIL_CONCHA], 4, 3)`
5. **Transição `>D` — Sincronização Temporal (`DESPEJAR`):**
   - Cálculo: `maxTime(3, 5, 3, 4) = Int.max(8, 7) = 8`
   - Saída: `("C1", DESPEJAR, [CIL_CONCHA], 2, 8)` *(início em t = 8 u.t., duração: 2 u.t.)*
6. **Transição `>Fim` — Encerramento (`FIM`):**
   - Saída: `("C1", FIM, [NSA], 0, 10)` *(tempo total do ciclo: 10 u.t.)*
     
# Simulação da Retroescavadeira (4-DOF) — Wokwi (Arduino Nano)

Projeto da Fase 2 desenvolvido para a disciplina de **Projeto Integrado Multidisciplinar (PIM)** em Mecatrónica, simulando uma retroescavadeira articulada de 4 graus de liberdade (4-DOF) controlada por **Arduino Nano** no ambiente **Wokwi**.

## Estrutura no repositório

Esta pasta contém os ficheiros da simulação do Wokwi dentro de `Fase-2_Retroescavadeira/wokwi-arduino-nano/`:

- `Fase-2_Retroescavadeira/wokwi-arduino-nano/retroescavadeira.ino`: código-fonte em C++ para o Arduino Nano.
- `Fase-2_Retroescavadeira/wokwi-arduino-nano/diagram.json`: execução da simulaçao
- `Fase-2_Retroescavadeira/wokwi-arduino-nano/wokwi.toml`: configuração do simulador Wokwi e caminhos do firmware compilado.
- `Fase-2_Retroescavadeira/wokwi-arduino-nano/videos/simulacao-1.mp4` e `.../videos/simulacao-2.mp4`: vídeos da simulação em execução.

## Arquitetura e funcionamento

- **Máquina de estados não bloqueante (`millis()`):** executa o ciclo automático de 7 etapas com retorno à posição neutra (`90°`) sem travar o loop principal.
- **Controlo via Serial:** envia `A` para iniciar ou retomar o ciclo e `P` para pausar.
- **Deteção de obstáculo:** o sensor ultrassónico HC-SR04 monitoriza obstáculos e interrompe as rodas durante o giro até o caminho ficar livre.
- **Sinalização sonora:** buzzer indica eventos/conclusão do ciclo conforme a lógica do firmware.

## 🔌 Diagrama de Conexões (Pinout — Arduino Nano)

### 1. Servomotores SG90 (`D2` a `D9`)

| Pino Arduino Nano | Objeto no Código | Tipo de Servo | Função / Movimento | Alimentação (`VCC` / `GND`) |
| :--- | :--- | :--- | :--- | :--- |
| **`D2`** | `rodaAntEsq` | SG90 `360°` | Roda anterior esquerda (`90°` parado; bloqueada em alerta de obstáculo) | **VCC:** Fonte `5V–6V` \| **GND:** Fonte + `GND` comum |
| **`D3`** | `rodaAntDir` | SG90 `360°` | Roda anterior direita (`90°` parado; bloqueada em alerta de obstáculo) | **VCC:** Fonte `5V–6V` \| **GND:** Fonte + `GND` comum |
| **`D4`** | `rodaPosEsq` | SG90 `360°` | Roda posterior esquerda (`90°` parado; bloqueada em alerta de obstáculo) | **VCC:** Fonte `5V–6V` \| **GND:** Fonte + `GND` comum |
| **`D5`** | `rodaPosDir` | SG90 `360°` | Roda posterior direita (`90°` parado; bloqueada em alerta de obstáculo) | **VCC:** Fonte `5V–6V` \| **GND:** Fonte + `GND` comum |
| **`D6`** | `lancaFrontal` | SG90 `180°` | Lança frontal (`angLancaF`, neutro em `90°`, ciclo de 7 etapas / ajuste `W`/`w`) | **VCC:** Fonte `5V–6V` \| **GND:** Fonte + `GND` comum |
| **`D7`** | `paFrontal` | SG90 `180°` | Pá frontal (`angPaF`, neutro em `90°`, ciclo de 7 etapas / ajuste `U`/`u`) | **VCC:** Fonte `5V–6V` \| **GND:** Fonte + `GND` comum |
| **`D8`** | `lancaTraseira` | SG90 `180°` | Lança traseira (`angLancaT`, neutro em `90°`, ciclo de 7 etapas / ajuste `V`/`v`) | **VCC:** Fonte `5V–6V` \| **GND:** Fonte + `GND` comum |
| **`D9`** | `paTraseira` | SG90 `180°` | Pá traseira (`angPaT`, neutro em `90°`, ciclo de 7 etapas / ajuste `X`/`x`) | **VCC:** Fonte `5V–6V` \| **GND:** Fonte + `GND` comum |

---

### 2. Bluetooth, Sensor Ultrassônico, Buzzer e Alimentação

| Componente / Módulo | Pino / Terminal | Conexão no Circuito | Função no Código |
| :--- | :--- | :--- | :--- |
| **Bluetooth (`SoftwareSerial`)** | `D10` (`RX` do Nano) | `TX` do módulo Bluetooth | Recebe comandos (`F`, `B`, `L`, `R`, `S`, `A`, `P`/`p`, `1`–`4`, `W`/`w`, `U`/`u`, `V`/`v`, `X`/`x`) |
| **Bluetooth (`SoftwareSerial`)** | `D11` (`TX` do Nano) | `RX` do módulo Bluetooth *(usar divisor resistivo se módulo for `3,3V`)* | Envio de dados seriais do Arduino para o módulo |
| **Sensor Ultrassônico HC-SR04** | `TRIG` | `A0` (`PINO_TRIG`) | Pulso de disparo para leitura de distância a cada `80 ms` |
| **Sensor Ultrassônico HC-SR04** | `ECHO` | `A1` (`PINO_ECHO`) | Mede o eco (`< 15 cm` ativa alerta e trava rodas; libera em `>= 20 cm`) |
| **Sensor Ultrassônico HC-SR04** | `VCC` / `GND` | `5V` do Nano / `GND` comum | Alimentação lógica e referência comum |
| **Módulo Buzzer 5V Ativo** | Sinal (`+` / `S`) | `A2` (`PINO_BUZZER`) | Bipe intermitente (`1400 Hz` / `200 ms`) no alerta e bipe final (`1600 Hz` / `120 ms`) |
| **Módulo Buzzer 5V Ativo** | `-` / `GND` | `GND` comum | Referência comum do circuito |
| **Fonte Externa (`5V–6V`, `3A`)** | `+` (`VCC`) | Barramento dos 8 servos + capacitor `470µF–1000µF / 16V` (`+`) | Alimentação exclusiva dos servos (**não** ligar ao `5V` do Nano) |
| **Fonte Externa (`5V–6V`, `3A`)** | `-` (`GND`) | Barramento dos servos + capacitor (`-`, faixa clara) + `GND` do Nano | **`GND` comum obrigatório** para referência do sinal PWM |

---

### ⚠️ Precauções de Segurança na Montagem Física
* **Alimentação dedicada:** Nunca alimente os 8 servomotores pelo pino `5V` do Arduino Nano ou pela USB.
* **`GND` comum obrigatório:** Mantenha o `GND` da fonte externa de `5V–6V` interligado ao `GND` do Arduino Nano.
* **Desacoplamento:** Conecte o capacitor eletrolítico de `470 µF` a `1000 µF` (`16V`) em paralelo na alimentação dos servos, respeitando a polaridade (`-` no `GND`).

### Modelagem Mecânica 3D (Fusion 360)

A modelagem mecânica do projeto da retroescavadeira (escala 1:25) está reunida na pasta do Fusion 360 em um arquivo consolidado no formato `.dwg`, contemplando o conjunto estrutural e os componentes planejados para a montagem e impressão 3D em PLA (chassi, rodas, cabine, lanças frontal e traseira, caçambas/conchas, suportes e fixações).

---

# Simulação da Retroescavadeira (4-DOF) — Wokwi (ESP32)

Segunda versão da simulação da Fase 2, agora com um **ESP32 (DevKit C V4)** no ambiente **Wokwi**. É uma versão de teste da lógica do robô: os canais que no robô real passam por uma placa **PCA9685** (e controle por Wi-Fi) são ligados diretamente a GPIOs do ESP32, e o controle é feito pelo **Monitor Serial** do Wokwi.

## Estrutura no repositório

Arquivos em `Fase-2_Retroescavadeira/wokwi-esp32/`:

- `Fase-2_Retroescavadeira/wokwi-esp32/sketch.ino`: código-fonte em C++ para o ESP32.
- `Fase-2_Retroescavadeira/wokwi-esp32/diagram.json`: diagrama do circuito simulado.
- `Fase-2_Retroescavadeira/wokwi-esp32/libraries.txt`: biblioteca usada (`ESP32Servo`).
- `Fase-2_Retroescavadeira/wokwi-esp32/captura-simulacao.png`: captura de tela do circuito.
- Link do projeto no Wokwi: *(adicionar link)*.

![Circuito da simulação no Wokwi com ESP32](Fase-2_Retroescavadeira/wokwi-esp32/captura-simulacao.png)

## Arduino Nano × ESP32

| Característica | Arduino Nano | ESP32 |
| :--- | :--- | :--- |
| Nível lógico | `5V` | `3,3V` |
| Biblioteca de servos | `Servo.h` | `ESP32Servo.h` |
| Servos na simulação | 8 (rodas, lanças e pás) | 6 (4 rodas + 2 lanças) |
| Sensor / buzzer | HC-SR04 e buzzer | Não incluídos nesta simulação |
| Controle | Bluetooth (`SoftwareSerial`) e Serial | Monitor Serial do Wokwi |
| Pinos | `D2`–`D9`, `A0`–`A2` | `GPIO 13, 14, 16, 17, 18, 19` |

## 🔌 Diagrama de Conexões (Pinout — ESP32)

| GPIO ESP32 | Servo no diagrama | Função / Movimento | Alimentação (`V+` / `GND`) |
| :--- | :--- | :--- | :--- |
| **`GPIO 13`** | `s_ae` | Roda anterior esquerda (`1500 µs` parada) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 14`** | `s_ad` | Roda anterior direita (`1500 µs` parada) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 16`** | `s_pe` | Roda posterior esquerda (`1500 µs` parada) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 17`** | `s_pd` | Roda posterior direita (`1500 µs` parada) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 18`** | `s_lf` | Lança frontal (neutro em `90°`) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 19`** | `s_lt` | Lança traseira (neutro em `90°`) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |

> Nesta versão a pá frontal e a concha traseira são fixas (sem servo), por isso os canais 5 e 7 não têm GPIO.

## Comandos pelo Monitor Serial

Digite uma letra e pressione Enter:

| Comando | Ação |
| :--- | :--- |
| `F` `B` `L` `R` `S` | Rodas: frente, trás, esquerda, direita, parar |
| `q` / `a` | Lança frontal: sobe / desce |
| `e` / `d` | Lança traseira: sobe / desce |
| `A` / `P` | Inicia o ciclo automático / pausa |
| `E` `D` `N` `T` | Escavar, despejar, neutro, transporte |
| `1` `2` `3` | Velocidade: lenta, média, rápida |

### ⚠️ Precauções na Montagem Física (ESP32)
* **Alimentação dedicada:** na simulação os servos usam o `5V` do ESP32, mas no robô real use fonte externa (`5V–6V`, `3A`) para os servos, com `GND` comum e capacitor de `470 µF` a `1000 µF` em paralelo.
* **Nível lógico:** os GPIOs do ESP32 operam em `3,3V`.
* **Pinos de boot:** evite `GPIO 0`, `2`, `12` e `15` para saídas críticas.

## Como executar

1. Abra o projeto no Wokwi (link acima) ou crie um projeto **ESP32** e importe `sketch.ino`, `diagram.json` e `libraries.txt`.
2. Inicie a simulação.
3. Abra o Monitor Serial e envie os comandos da tabela acima (`A` inicia o ciclo automático, `P` pausa).
