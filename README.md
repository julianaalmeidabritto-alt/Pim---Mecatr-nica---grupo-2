# PIM Mecatrônica — Grupo 2

Prototipagem de inovação mecatrônica com o robô bípede Otto DIY e prototipagem de retroescavadeira articulada (Robô Retro).\
**Disciplina:** Informática Aplicada | **Docente:** Prof. Dr. Robson Marinho da Silva | **Instituição:** UNEB — Engenharia Civil\
**Repositório:** https://github.com/julianaalmeidabritto-alt/Pim---Mecatr-nica---grupo-2

## 👥 Integrantes

* Juliana Kellen Brito de Almeida
* Luan Pereira (Luan Gustavo)
* Marcelo Custódio (Marcelo Juan)

---

## 📑 Índice

* [Estrutura do Repositório](#-estrutura-do-reposit%C3%B3rio)
* [Fase 1: Robô Otto DIY](#-fase-1-rob%C3%B4-otto-diy)
* [Fase 2: Retroescavadeira 4-DoF e Robô Retro](#-fase-2-retroescavadeira-4-dof-e-rob%C3%B4-retro)
* [Modelagem com Redes de Petri](#-modelagem-com-redes-de-petri)
* [Simulação Wokwi — Arduino Nano (4-DOF)](#-simula%C3%A7%C3%A3o-wokwi--arduino-nano-4-dof)
* [Simulação Wokwi — ESP32 (6 servos)](#-simula%C3%A7%C3%A3o-wokwi--esp32-6-servos)

---

## 🗂️ Estrutura do Repositório

```text
Pim---Mecatronica---grupo-2/
├── README.md
├── MANUAL_MONTAGEM.md
│
├── Fase-1_Otto/                         # Robô bípede Otto DIY
│   ├── codigo/
│   │   └── OttoS_BLE.ino                # Firmware (Arduino Nano + Bluetooth)
│   ├── relatorios/                      # Relatórios AV1_P1 a AV1_P4
│   └── redes-de-petri/
│       ├── danca/                       # Valsa do Otto (HPSim)
│       └── aplicacao-engenharia/        # Sistema de Vigilância Otto
│
└── Fase-2_Retroescavadeira/             # Proposta, simulações e protótipo físico (Robô Retro)
    ├── documentos/                      # Proposta, Arquitetura, Viabilidade, Redes de Petri e Fase 3 (LaTeX/PDF)
    ├── codigo-python/                   # rede_petri.py + rede_petri_saida.png
    ├── redes-de-petri/                  # Modelos HPSim (.hps/.pnml) e CPN Tools (.cpn)
    ├── modelagem-3d/                    # Fusion 360: .dwg, .obj e stl/
    ├── firmware/                        # firmware_retro_v6_wifi_pca9685.ino + controle_retro.html
    ├── midia/                         # Vistas Fusion 360, fotos da montagem, bancada e capturas
    ├── wokwi-arduino-nano/              # 8 servos, HC-SR04, buzzer, Bluetooth
    │   ├── retroescavadeira.ino
    │   ├── diagram.json
    │   ├── wokwi.toml
    │   └── videos/
    └── wokwi-esp32/                     # 6 servos, Monitor Serial e Rede de Petri final
        ├── sketch.ino
        ├── diagram.json
        ├── libraries.txt
        ├── captura-simulacao.png
        └── Rede_Petri_Robo_Retro_v6_HPSim.pnml
```

---

## 🤖 Fase 1: Robô Otto DIY

Montagem do robô Otto DIY com Arduino Nano, shield de expansão, 4 servomotores SG90, sensor ultrassônico HC-SR04 e buzzer, com estrutura impressa em 3D.

### Estrutura de Arquivos (`Fase-1_Otto/`)

* `Fase-1_Otto/relatorios/`: relatórios técnicos `AV1_P1` a `AV1_P4` (montagem, ligações, calibração e testes, modelagem da dança).
* `Fase-1_Otto/codigo/`: código `OttoS_BLE.ino` gravado no robô (Arduino Nano), com controle por Bluetooth e três funções novas: valsa (Rede de Petri), corrida de obstáculos e inspetor com sensor ultrassônico (estados, alerta sonoro e botão virtual por proximidade).
* `Fase-1_Otto/redes-de-petri/danca/`: Rede de Petri da *"Valsa do Otto"* (arquivo HPSim).
* `Fase-1_Otto/redes-de-petri/aplicacao-engenharia/`: Rede de Petri do *Sistema de Vigilância Otto* (mapeamento, vigilância e alerta).

### Vídeos dos Testes

* [Vídeo 1 — Teste de movimentação e sensores](https://drive.google.com/file/d/1ZWeRxMEs-itds_s8hMKcQkS-vprJxjhR/view)
* [Vídeo 2 — Execução das rotinas e modos de operação](https://drive.google.com/file/d/1HO5cToMnC6fx4-v974Nx6B1jUZ8hcoKo/view)

---

## 🚜 Fase 2: Retroescavadeira 4-DoF e Robô Retro

### 📋 Visão Geral

Este repositório reúne a documentação técnica da **Fase 2 do Projeto de Prototipagem para Inovação Mecatrônica (PIM — AV2_P1)** e sua evolução física e embarcada (**Robô Retro**, em escala aproximada de 1:25 para impressão 3D em PLA no **INOVAMECH**).

O projeto consiste na concepção, modelagem e integração de uma **Retroescavadeira Mecatrônica Articulada de 4 Graus de Liberdade (4-DoF)**, voltada à automação, precisão geométrica e redução de riscos operacionais na Engenharia Civil.

**Ciclo de operação:** recebe a ordem de coleta, coleta o material, leva ao local de descarga, deposita e aguarda a próxima ordem.

### 📑 Estrutura da Documentação (`Fase-2_Retroescavadeira/documentos/`)

| Arquivo | Tópico | Descrição do conteúdo |
| :--- | :--- | :--- |
| 📄 `Proposta do Projeto (Tópico 2) (1).pdf` | **2. Proposta do Projeto** | Problema na Engenharia Civil, objetivos, solução mecânica (PLA, tirantes de aço inox Ø1,5 mm, juntas, giro da torre e caçamba em V), modelagem preliminar no Fusion 360 e funcionalidades esperadas. |
| 📄 `Arquitetura Mecatrônica do Sistema (Tópico 3)...pdf` | **3. Arquitetura Mecatrônica** | Componentes e materiais (Arduino Nano, servos MG995/SG90, sensor HC-SR04, eixos M3 e buchas de latão), diagrama de blocos e integração entre mecânica, eletrônica, controle e segurança. |
| 🔷 `Rede_Petri_Retro.hps` | **4. Modelagem inicial** | Rede de Petri do ciclo da retroescavadeira (arquivo HPSim na pasta `redes-de-petri`). |
| 📄 `Viabilidade do Projeto (Tópico 5).pdf` | **5. Viabilidade do Projeto** | Justificativa dos materiais (PLA, aço inox M3, servos MG995/SG90, Arduino), recursos disponíveis no INOVAMECH, tempo estimado de impressão 3D (18 a 22 horas), ciclo PIM de execução e ações preventivas (capacitores de 470 µF e lubrificação com PTFE). |
| 📄 `relatorio_tecnico_robo_retro_fase3.tex` / `.pdf` | **Integração e diagnóstico** | Consolidação da integração física e embarcada, tabelas de diagnóstico, referências e plano de evolução. |
| 📄 `manual_montagem_robo_retro_fase3.pdf` | **Manual de montagem** | Guia em PDF (ver também [MANUAL_MONTAGEM.md](MANUAL_MONTAGEM.md)). |

### 🛠️ Tecnologias e Ferramentas Utilizadas

* **CAD / Prototipagem:** Autodesk Fusion 360
* **Manufatura Aditiva:** Impressão 3D FDM (PLA)
* **Controle e Processamento:** Arduino Nano (C/C++, `Servo.h`) e ESP32 (C/C++, `ESP32Servo.h` / `Adafruit PWM Servo Driver`)
* **Atuadores e Sensores:** Servomotores MG995 e SG90, driver PCA9685 (I2C), sensor ultrassônico HC-SR04 (planejado/futuro)
* **Modelagem e Simulação:** HPSim, CPN Tools, Wokwi e Python (NumPy)
* **Documentação:** LaTeX / Overleaf

### Integração física e estado atual do protótipo

* **Hardware:** ESP32 Dev Module, driver PCA9685 (`0x40`, `50 Hz`), 6 servomotores SG90 ativos (4 rodas de rotação contínua nos canais 0–3 e 2 lanças de 180° nos canais 4 e 6; pá e concha fixas nesta etapa), bateria Li-ion 7,4 V (1300 mAh) com conversor *step-down* (*buck*) calibrado para 5,0 V regulados no borne da PCA9685 (modelo e corrente máxima do módulo físico não confirmados visualmente na foto).
* **Firmware e rede:** `firmware_retro_v6_wifi_pca9685.ino` com máquina de estados não bloqueante (`millis()`), *watchdog* de parada das rodas em 0,5 s sem comando, AP Wi-Fi `Robo_Retro` (senha `retro1234`), interface web `controle_retro.html` em `http://192.168.4.1` (`/`, `/cmd`, `/estado` a cada 150 ms) e Serial a 115200 bps.
* **Ensaios e limitações:** lógica validada em simulação (ciclo automático de 7,0 s). No protótipo físico, a lança dianteira opera de forma fluida; a lança traseira possui servo funcional e responsivo, mas apresenta travamentos na subida e na descida (causa ainda não confirmada por testes). Sem sensores físicos (HC-SR04 e buzzer não implementados nesta etapa).
* **Simulação Wokwi (ESP32):** https://wokwi.com/projects/483713730777584641 — utiliza 6 servos ligados diretamente aos GPIOs 13, 14, 16, 17, 18 e 19 (sem PCA9685 nativa no simulador).
* **Manual de montagem:** [MANUAL_MONTAGEM.md](MANUAL_MONTAGEM.md).

### Melhorias propostas (v3)

1. **Torre giratória traseira:** anel de giro (mesa rotativa com pista de esferas ou rolete de encosto em nylon/PTFE) entre o chassi e o berço traseiro.
2. **Articulação completa da lança:** cinemática de lança com braço secundário (*stick*) e tirantes/links paralelos.
3. **Concha e pá ativas:** acionamento dos dois graus de liberdade hoje fixos usando canais livres da PCA9685 e geometria de alavanca/cames.
4. **Servos de maior torque e potência:** migração para atuadores de engrenagem metálica (ex.: MG90S ou MG995 conforme encaixe), conversor *step-down* redimensionado e capacitor de desacoplamento (1000 µF ou superior).
5. **Firmware, telemetria e sensoriamento:** expansão de limites (`min`/`max`) e `INVERTE[]`, atualização do JSON `/estado` e SVG, instalação do HC-SR04 (com divisor de tensão em `ECHO`) e buzzer.

---

## 📐 Modelagem com Redes de Petri

Documentação técnica das modelagens, formulação matricial e simulações computacionais desenvolvidas para o ciclo operacional do braço mecânico articulado (retroescavadeira).

### Estrutura de Arquivos (`Fase-2_Retroescavadeira/`)

* 📄 `Fase-2_Retroescavadeira/documentos/Relatório Técnico - Redes de Petri.pdf` — Relatório técnico completo contendo a formulação matemática, modelagem no HPSim, simulação em Python e modelagem de alto nível no CPN Tools.
* 🐍 `Fase-2_Retroescavadeira/codigo-python/rede_petri.py` — Script em Python (NumPy) para cálculo das matrizes e simulação da evolução das marcações (`M0` a `M5`).
* 🖼️ `Fase-2_Retroescavadeira/codigo-python/rede_petri_saida.png` — Captura da saída de execução no terminal validando as matrizes `Pre`, `Post`, `C` e a evolução das marcações.
* 🔷 `Fase-2_Retroescavadeira/redes-de-petri/Rede_Petri_Retro.hps` — Modelagem da Rede de Petri Lugar-Transição inicial no software **HPSim**.
* 🎨 `Fase-2_Retroescavadeira/redes-de-petri/Rede_Petri_Escavadeira_Final_colorida.cpn` — Modelagem da Rede de Petri Colorida no software **CPN Tools**.
* 🏁 `Fase-2_Retroescavadeira/wokwi-esp32/Rede_Petri_Robo_Retro_v6_HPSim.pnml` — **Rede de Petri final (v6 / PNML)** modelada após a conclusão do protótipo físico e do firmware ESP32.

### Etapa 1: Rede de Petri Lugar-Transição e Álgebra Linear (HPSim + Python)

Rede composta por **6 lugares** (`P1` a `P6`) e **5 transições** (`T1` a `T5`) representando o ciclo contínuo e reversível da retroescavadeira (livre de *deadlocks*):

* **Lugares:** `P1_Início`, `P2_Pós_Braço`, `P3_Escavar`, `P4_Girar Torre`, `P5_Despejar`, `P6_FIM`.
* **Transições:** `T1_Posicionar`, `T2_Transição(Decisão)` (paralelismo), `T3_Sincronização`, `T4_Finalizar`, `T5_Aguardando` (retorno cíclico).

| Lugar | `Pre` (`T1` ... `T5`) | `Post` (`T1` ... `T5`) | `C = Post - Pre` (`T1` ... `T5`) |
| :--- | :---: | :---: | :---: |
| **P1 (Início)** | `[1, 0, 0, 0, 0]` | `[0, 0, 0, 0, 1]` | `[-1,  0,  0,  0,  1]` |
| **P2 (Pós_Braço)** | `[0, 1, 0, 0, 0]` | `[1, 0, 0, 0, 0]` | `[ 1, -1,  0,  0,  0]` |
| **P3 (Escavar)** | `[0, 0, 1, 0, 0]` | `[0, 1, 0, 0, 0]` | `[ 0,  1, -1,  0,  0]` |
| **P4 (Girar Torre)** | `[0, 0, 1, 0, 0]` | `[0, 1, 0, 0, 0]` | `[ 0,  1, -1,  0,  0]` |
| **P5 (Despejar)** | `[0, 0, 0, 1, 0]` | `[0, 0, 1, 0, 0]` | `[ 0,  0,  1, -1,  0]` |
| **P6 (FIM)** | `[0, 0, 0, 0, 1]` | `[0, 0, 0, 1, 0]` | `[ 0,  0,  0,  1, -1]` |

* **M<sub>0</sub>:** `[1, 0, 0, 0, 0, 0]` — Habilitada: `['T1']`
* **M<sub>1</sub> (após T1):** `[0, 1, 0, 0, 0, 0]` — Habilitada: `['T2']`
* **M<sub>2</sub> (após T2):** `[0, 0, 1, 1, 0, 0]` — Habilitada: `['T3']` *(execução paralela em P3 e P4)*
* **M<sub>3</sub> (após T3):** `[0, 0, 0, 0, 1, 0]` — Habilitada: `['T4']` *(sincronização concluída)*
* **M<sub>4</sub> (após T4):** `[0, 0, 0, 0, 0, 1]` — Habilitada: `['T5']`
* **M<sub>5</sub> (após T5):** `[1, 0, 0, 0, 0, 0]` — Habilitada: `['T1']` *(retorno cíclico à marcação inicial)*

```bash
pip install numpy
python Fase-2_Retroescavadeira/codigo-python/rede_petri.py
```

<details> <summary><strong>📄 Ver código-fonte completo de <code>rede_petri.py</code></strong></summary>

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

![Saída da execução do script rede_petri.py](Fase-2_Retroescavadeira/codigo-python/rede_petri_saida.png)

### Etapa 2: Rede de Petri Colorida (CPN Tools)

Modelagem de alto nível com rastreamento de atuadores, etapas intermediárias de comutação (`B>D Troca Atuador` e `C>D Troca Atuador`) e temporização das operações.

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

1. **Início (`INICIO`):** `1` `("C1", INICIO, [NSA], 0, 0)`
2. **Transição `A` — Posicionamento (`A: POS_BRAÇO`):** `("C1", POS_BRACO, [CIL_LANCA, CIL_BRACO], 3, 0)`
3. **Transição `>B>C` — Execução Paralela:** `B` (`ESCAVAR`, `[CIL_BRACO, CIL_CONCHA]`, duração `5`, `t=3`) e `C` (`GIRAR_TORRE`, `[MOTOR_GIRO]`, duração `4`, `t=3`)
4. **Transições `B>D` e `C>D` — Troca de Atuadores:** `B>D Troca Atuador` e `C>D Troca Atuador` com `[CIL_CONCHA]`
5. **Transição `>D` — Sincronização Temporal:** `maxTime(3, 5, 3, 4) = 8` → `("C1", DESPEJAR, [CIL_CONCHA], 2, 8)`
6. **Transição `>Fim` — Encerramento:** `("C1", FIM, [NSA], 0, 10)`

### Etapa 3: Rede de Petri Final do Protótipo (`Rede_Petri_Robo_Retro_v6_HPSim.pnml`)

Modelagem Lugar-Transição em formato PNML (**14 lugares** e **16 transições**) representando fielmente a máquina de estados implementada no firmware final (`v6`) do ESP32:

* **Marcação inicial:** `P0_PARADO = 1`, `P2_SELEC_TRAS = 1` (lança traseira ativa por padrão) e `P13_R_RODAS = 1` (recurso compartilhado das rodas).
* **Modos de operação:** alternância de lança (`T0_CMD_H_FRENTE`, `T0_CMD_J_TRAS`), deslocamento manual com *watchdog* (`P3_MANUAL_RODAS` / `T2_STOP_TIMEOUT`), ajuste incremental de braço (`P4_MANUAL_BRACO`), macros únicas (`P12_ACAO_UNICA` para `E`, `D`, `N`, `T`) e ciclo automático temporizado (`P5` a `P11`, com etapas de `600 ms`, `1000 ms` e `1200 ms`) com exclusão mútua sobre `P13_R_RODAS` durante o giro de ida e volta.

---

## 🎮 Simulação Wokwi — Arduino Nano (4-DOF)

Arquivos em `Fase-2_Retroescavadeira/wokwi-arduino-nano/`: `retroescavadeira.ino`, `diagram.json`, `wokwi.toml` e `videos/simulacao-1.mp4` / `simulacao-2.mp4`.

* **Máquina de estados não bloqueante (`millis()`):** executa o ciclo automático de 7 etapas com retorno à posição neutra (`90°`).
* **Controle via Serial:** `A` inicia/retoma e `P` pausa.
* **Detecção de obstáculo:** HC-SR04 interrompe as rodas durante o giro até o caminho ficar livre.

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

### 2. Bluetooth, Sensor Ultrassônico, Buzzer e Alimentação

| Componente / Módulo | Pino / Terminal | Conexão no Circuito | Função no Código |
| :--- | :--- | :--- | :--- |
| **Bluetooth (`SoftwareSerial`)** | `D10` (`RX` do Nano) | `TX` do módulo Bluetooth | Recebe comandos (`F`, `B`, `L`, `R`, `S`, `A`, `P`/`p`, `1`–`4`, `W`/`w`, `U`/`u`, `V`/`v`, `X`/`x`) |
| **Bluetooth (`SoftwareSerial`)** | `D11` (`TX` do Nano) | `RX` do módulo Bluetooth *(divisor resistivo se `3,3V`)* | Envio de dados seriais do Arduino para o módulo |
| **Sensor Ultrassônico HC-SR04** | `TRIG` | `A0` (`PINO_TRIG`) | Pulso de disparo para leitura de distância a cada `80 ms` |
| **Sensor Ultrassônico HC-SR04** | `ECHO` | `A1` (`PINO_ECHO`) | Mede o eco (`< 15 cm` ativa alerta e trava rodas; libera em `>= 20 cm`) |
| **Módulo Buzzer 5V Ativo** | Sinal (`+` / `S`) | `A2` (`PINO_BUZZER`) | Bipe intermitente (`1400 Hz` / `200 ms`) no alerta e bipe final (`1600 Hz` / `120 ms`) |
| **Fonte Externa (`5V–6V`, `3A`)** | `+` / `-` | Barramento dos 8 servos + capacitor `470µF–1000µF / 16V` | Alimentação exclusiva dos servos + `GND` comum obrigatório |

---

## ⚡ Simulação Wokwi — ESP32 (6 servos)

* **Link do projeto:** https://wokwi.com/projects/483713730777584641
* **Arquivos:** `Fase-2_Retroescavadeira/wokwi-esp32/` (`sketch.ino`, `diagram.json`, `libraries.txt`, `captura-simulacao.png`, `Rede_Petri_Robo_Retro_v6_HPSim.pnml`).

![Circuito da simulação no Wokwi com ESP32](Fase-2_Retroescavadeira/wokwi-esp32/captura-simulacao.png)

| Característica | Arduino Nano | ESP32 |
| :--- | :--- | :--- |
| Nível lógico | `5V` | `3,3V` |
| Biblioteca de servos | `Servo.h` | `ESP32Servo.h` |
| Servos na simulação | 8 (rodas, lanças e pás) | 6 (4 rodas + 2 lanças) |
| Sensor / buzzer | HC-SR04 e buzzer | Não incluídos nesta simulação |
| Controle | Bluetooth (`SoftwareSerial`) e Serial | Monitor Serial do Wokwi |
| Pinos | `D2`–`D9`, `A0`–`A2` | `GPIO 13, 14, 16, 17, 18, 19` |

| GPIO ESP32 | Servo no diagrama | Função / Movimento | Alimentação (`V+` / `GND`) |
| :--- | :--- | :--- | :--- |
| **`GPIO 13`** | `s_ae` | Roda anterior esquerda (`1500 µs` parada) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 14`** | `s_ad` | Roda anterior direita (`1500 µs` parada) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 16`** | `s_pe` | Roda posterior esquerda (`1500 µs` parada) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 17`** | `s_pd` | Roda posterior direita (`1500 µs` parada) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 18`** | `s_lf` | Lança frontal (neutro em `90°`) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |
| **`GPIO 19`** | `s_lt` | Lança traseira (neutro em `90°`) | **V+:** `5V` do ESP32 \| **GND:** `GND` do ESP32 |

* **Comandos (Serial / Web):** `F`, `B`, `L`, `R`, `S` (rodas); `q`/`a` (lança frontal); `e`/`d` (lança traseira); `A`/`P` (ciclo automático / pausa); `E`, `D`, `N`, `T` (ações); `1`, `2`, `3` (velocidades).
* **Segurança física:** no robô real, use alimentação externa regulada (bateria Li-ion 7,4 V + conversor *step-down* em 5,0 V no borne da PCA9685) com `GND` comum e capacitor de desacoplamento; evite `GPIO 0`, `2`, `12` e `15` em saídas críticas.
