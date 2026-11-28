# ✈️ SkyManager - Sistema de Gerenciamento de Operações Aéreas

Implementação do Trabalho Prático (Etapa 1) desenvolvido para a disciplina de **Programação II (2025/2)** do Departamento de Informática da **Universidade Federal do Espírito Santo (UFES)**.

## 📋 Sobre o Projeto

O **SkyManager** é um protótipo simplificado de um sistema de gestão de operações aéreas implementado em **linguagem C**. O sistema tem como foco controlar digitalmente as operações de uma companhia aérea, gerenciando dados como voos diários, passageiros transportados, funcionários atuando em turnos, reservas e alocação de aeronaves.

## 🎯 Objetivos e Conceitos Aplicados

Este projeto coloca em prática os conceitos fundamentais abordados ao longo da disciplina:
- **Tipos Abstratos de Dados (TADs):** Construção de TADs opacos e genéricos para garantir o encapsulamento e a modularização do código.
- **Alocação Dinâmica de Memória:** Gerenciamento eficiente de ponteiros e memória em tempo de execução (sem vazamentos de memória).
- **Modularização:** Separação clara entre arquivos de cabeçalho (`.h`) e implementação (`.c`).

## 🛠️ Como Compilar e Executar

Para compilar o projeto utilizando o `gcc` (ou o `Makefile` disponível no repositório):

```bash
# Caso possua Makefile na raiz:
make

# Ou compilando manualmente todos os arquivos .c:
gcc -Wall -Wextra -g *.c -o skymanager
```

Para executar o programa:

```bash
./skymanager
```

*(Opcional: Para testar utilizando redirecionamento de entrada/saída ou verificar vazamento de memória com Valgrind)*:
```bash
valgrind --leak-check=full ./skymanager < entrada.txt > saida.txt
```

## 📁 Estrutura do Repositório

- `src/` ou arquivos `.c`: Implementação das funções e lógica dos TADs.
- `include/` ou arquivos `.h`: Interfaces e definições dos TADs opacos/genéricos.
- `main.c`: Ponto de entrada e controle principal do fluxo do sistema.
- `Makefile`: Script para automação da compilação.

## 👨‍💻 Autor(a)

Desenvolvido por **Hydrech Mahoungou** — Graduação em Engenharia de Computação (UFES).
