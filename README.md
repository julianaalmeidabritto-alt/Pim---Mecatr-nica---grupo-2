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
- [Fase 2: Retroescavadeira 4-DoF e Robô Retro](#-fase-2-retroescavadeira-4-dof-e-robô-retro)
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
    └── wokwi-esp32/                     # 6 servos, Monitor Serial
        ├── sketch.ino
        ├── diagram.json
        ├── libraries.txt
        └── captura-simulacao.png
