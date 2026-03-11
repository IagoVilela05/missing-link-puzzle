# Elo Maluco Solver 🧩⚙️

🇺🇸 **English** | 🇧🇷 **Português**

## 🇧🇷 Português

Este projeto demonstra a resolução automatizada do quebra-cabeça "Elo Maluco" através de um algoritmo desenvolvido em C++. A solução explora a árvore de estados do jogo para encontrar o caminho mais curto até a vitória, utilizando manipulação direta de bits para máxima performance.

Foi estruturado no âmbito da disciplina de **Projeto e Análise de Algoritmos (ECOI2207)** do curso de Engenharia de Computação da **UNIFEI**.

### 🚀 Funcionalidades Principais
* **Busca em Largura (BFS):** Algoritmo de travessia em grafos que garante matematicamente o menor número de movimentos para resolver o quebra-cabeça.
* **Otimização Extrema (Bitwise):** Mapeamento do estado inteiro do jogo (16 peças) em uma única variável de 64 bits (`uint64_t`). Transições de estado são feitas via *bitshifts*, reduzindo o tempo de busca para frações de segundo.
* **Parsing de XML:** Integração com a biblioteca `tinyxml2` para leitura de estados embaralhados e geração automatizada do arquivo de saída contendo os passos da solução.
* **Build Automatizado:** Estruturação e compilação otimizada (`-O3`) gerenciada via **CMake**.

---

## 🇺🇸 English

This project demonstrates the automated resolution of the "Elo Maluco" (Crazy Link) puzzle through an algorithm developed in C++. The solution explores the game's state tree to find the shortest path to victory, using direct bit manipulation for maximum performance.

It was developed for the **Design and Analysis of Algorithms (ECOI2207)** course of the Computer Engineering program at **UNIFEI**.

### 🚀 Key Features
* **Breadth-First Search (BFS):** Graph traversal algorithm that mathematically guarantees the minimum number of moves to solve the puzzle.
* **Extreme Optimization (Bitwise):** Mapping of the entire game state (16 pieces) into a single 64-bit variable (`uint64_t`). State transitions are performed via bitshifts, reducing the search time to fractions of a second.
* **XML Parsing:** Integration with the `tinyxml2` library for reading scrambled states and automatically generating the output file containing the solution steps.
* **Automated Build:** Optimized compilation (`-O3`) and project structuring managed via **CMake**.

---

## 📁 Estrutura de Arquivos / File Structure

```text
.
├── build/                                 # Diretório de binários (gerado via CMake)
├── data/                                  # Instâncias de testes e exemplos em XML
│   ├── EloMaluco_estadoAtual_exemplo.xml
│   ├── EloMaluco_estadoAtual_teste01.xml
│   └── ...
├── src/                                   # Códigos-fonte da aplicação (C/C++)
│   ├── application.cpp                    # Lógica principal, BFS e manipulação de bits
│   ├── application.hpp                    # Cabeçalhos da aplicação
│   ├── main.cpp                           # Ponto de entrada do programa
│   ├── tinyxml2.cpp                       # Biblioteca para parsing de XML
│   └── tinyxml2.h                         # Cabeçalho da biblioteca XML
├── CMakeLists.txt                         # Arquivo de configuração de compilação
├── Technical_Report.pdf                   # Relatório técnico e metodologia (IEEE)
└── README.md                              # Este arquivo
```
---
Desenvolvido por [Iago Vieira Vilela](https://github.com/Iago-VVilela)



