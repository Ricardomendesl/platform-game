
Um jogo de plataforma 2D em estilo arcade desenvolvido inteiramente em **Linguagem C** utilizando a biblioteca **Allegro 5**. O projeto simula mecânicas clássicas de jogos de plataforma com foco em boas práticas de programação, modularização e gerenciamento de memória.

## 🚀 Conceitos Técnicos Aplicados

Este projeto foi construído para consolidar conceitos fundamentais de desenvolvimento de software de baixo nível e arquitetura de sistemas:

* **Arquitetura Modular em C:** Divisão clara de responsabilidades entre módulos de controle (`Joystick`), física de cenário (`mapelementos`), entidades (`Square`) e o loop principal do jogo.
* **Máquina de Estados Finita (FSM):** Implementada para gerenciar as telas do jogo (Menu Principal, Gameplay, Game Over e Vitória) e os estados de animação do personagem (parado, correndo, pulando, abaixado e escalando).
* **Física de Plataforma Customizada:** Implementação manual de gravidade, forças de pulo, atrito e cálculo preciso de caixas de colisão (*hitboxes* e *hurtboxes*) para interações laterais e verticais.
* **Mecânicas Dinâmicas:** Sistema de plataformas móveis que reagem ao peso do jogador (caixotes que caem) e comportamento automatizado de patrulha para inimigos.
* **Algoritmo de Câmera Deslocada (Scrolling):** Sistema de paginação que acompanha o deslocamento do jogador no eixo X, renderizando o cenário dinamicamente com base nas coordenadas do mundo.

## 🛠️ Tecnologias e Ferramentas
* **Linguagem:** C (Padrão ISO)
* **Ambiente de Desenvolvimento:** Linux (Ubuntu)
* **Biblioteca Gráfica:** Allegro 5 (Módulos: Font, Primitives, Image)
* **Compilador/Construção:** GCC & GNU Make

## 🏗️ Estrutura do Repositório
* `/src`: Arquivos de código-fonte (`.c`).
* `/include`: Arquivos de cabeçalho (`.h`).
* `/sprites_uso`: Assets gráficos do jogo.

## ⚙️ Como Compilar e Executar

### Pré-requisitos
Certifique-se de possuir o compilador `gcc`, a ferramenta `make` e as dependências do Allegro 5 instaladas em seu ambiente Linux. 

No Ubuntu/Debian, você pode instalar o Allegro via:
```bash
sudo apt-get install liballegro5-dev
