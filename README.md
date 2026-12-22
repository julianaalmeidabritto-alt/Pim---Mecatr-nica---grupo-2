# PIM Mecatrônica — Grupo 2

Prototipagem de inovação mecatrônica com o robô bípede Otto DIY e prototipagem de retroescavadeira articulada (Robô Retro).  
**Disciplina:** Informática Aplicada | **Docente:** Prof. Dr. Robson Marinho da Silva | **Instituição:** UNEB — Engenharia Civil  
**Repositório:** https://github.com/julianaalmeidabritto-alt/Pim---Mecatr-nica---grupo-2

## 👥 Integrantes
- Juliana Kellen Brito de Almeida
- Luan Pereira (Luan Gustavo)
- Marcelo Custódio (Marcelo Juan)

---

## 📑 Índice
- [Estrutura do Repositório](#-estrutura-do-repositório)
- [Fase 1: Robô Otto DIY](#-fase-1-robô-otto-diy)
- [Fase 2: Retroescavadeira 4-DoF](#-fase-2-retroescavadeira-4-dof)
- [Fase 3: Robô Retro (ESP32 + PCA9685 + Wi-Fi)](#-fase-3-robô-retro-esp32--pca9685--wi-fi)
- [Modelagem com Redes de Petri](#-modelagem-com-redes-de-petri)
- [Simulação Wokwi — Arduino Nano (4-DOF)](#-simulação-wokwi--arduino-nano-4-dof)
- [Simulação Wokwi — ESP32 (6 servos)](#-simulação-wokwi--esp32-6-servos)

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
├── Fase-2_Retroescavadeira/             # Proposta e simulações iniciais (4-DoF)
│   ├── documentos/                      # Proposta, Arquitetura, Viabilidade e Relatório de Redes de Petri (PDF)
│   ├── codigo-python/                   # rede_petri.py + rede_petri_saida.png
│   ├── redes-de-petri/                  # Modelos HPSim (.hps) e CPN Tools (.cpn)
│   ├── modelagem-3d/                    # Fusion 360: .dwg, .obj e stl/
│   ├── wokwi-arduino-nano/              # 8 servos, HC-SR04, buzzer, Bluetooth
│   │   ├── retroescavadeira.ino
│   │   ├── diagram.json
│   │   ├── wokwi.toml
│   │   └── videos/
│   └── wokwi-esp32/                     # 6 servos, Monitor Serial
│       ├── sketch.ino
│       ├── diagram.json
│       ├── libraries.txt
│       └── captura-simulacao.png
│
└── Fase-3_Retroescavadeira/             # Protótipo físico e integração atual (Robô Retro)
    ├── firmware/
    │   ├── firmware_retro_v6_wifi_pca9685.ino
    │   └── controle_retro.html
    ├── documentos/
    │   ├── relatorio_tecnico_robo_retro_fase3.tex
    │   ├── relatorio_tecnico_robo_retro_fase3.pdf
    │   ├── manual_montagem_robo_retro_fase3.pdf
    │   └── apresentacao_fase3.pdf
    ├── redes-de-petri/
    │   └── Rede_Petri_Robo_Retro_v6_HPSim.pnml
    └── midia/
        ├── fusion_360_vistas.jpg
        ├── robo_retro_lateral.jpeg
        ├── robo_retro_bancada_3q.jpeg
        ├── robo_retro_superior.jpeg
        ├── montagem_bancada.jpeg
        ├── rede_petri_hpsim.jpeg
        └── wokwi_6servos.jpeg
