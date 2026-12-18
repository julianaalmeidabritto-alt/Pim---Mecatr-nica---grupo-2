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

## 🤖 Fase 1: Montagem, programação e modelagem do Otto

Montagem do robô Otto DIY com Arduino Nano, shield de expansão, 4 servomotores SG90, sensor ultrassônico HC-SR04 e buzzer, com estrutura impressa em 3D.

### Estrutura de Arquivos (`fase-1/`)
- `fase-1/relatorios/`: relatórios técnicos `AV1_P1` a `AV1_P4` (montagem, ligações, calibração e testes, modelagem da dança).
- `fase-1/codigo/`: código `OttoS_BLE.ino` gravado no robô (Arduino Nano), com controle por Bluetooth e três funções novas: valsa (Rede de Petri), corrida de obstáculos e inspetor com sensor ultrassônico (estados, alerta sonoro e botão virtual por proximidade).
- `fase-1/Rede petri danca/`: Rede de Petri da *"Valsa do Otto"* (arquivo HPSim).
- `fase-1/Rede petri aplicacao na engenharia/`: Rede de Petri do *Sistema de Vigilância Otto* (mapeamento, vigilância e alerta).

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

### 📑 Estrutura da Documentação (`fase-2/documentos/`)

| Arquivo | Tópico | Descrição do conteúdo |
| :--- | :--- | :--- |
| 📄 `Proposta do Projeto (Tópico 2) (1).pdf` | **2. Proposta do Projeto** | Problema na Engenharia Civil, objetivos, solução mecânica (PLA, tirantes de aço inox Ø1,5 mm, juntas, giro da torre e caçamba em V), modelagem preliminar no Fusion 360 e funcionalidades esperadas. |
| 📄 `Arquitetura Mecatrônica do Sistema (Tópico 3)...pdf` | **3. Arquitetura Mecatrônica** | Componentes e materiais (Arduino Nano, servos MG995/SG90, sensor HC-SR04, eixos M3 e buchas de latão), diagrama de blocos e integração entre
