# Refatoração de Códigos Legados — AEDS I e II
Este repositório reúne implementações em linguagem **C** refatoradas de algoritmos e estruturas de dados clássicos extraídos da obra *Projeto de Algoritmos com Implementações em Pascal e C*, de Nivio Ziviani (2011), amplamente utilizada nas disciplinas de **Algoritmos e Estruturas de Dados (AEDS) I e II**.

O projeto é fruto de uma pesquisa desenvolvida na **Universidade Federal de Viçosa — Campus Florestal (UFV - CAF)**, com o objetivo de aprimorar a legibilidade, a manutenibilidade e a compreensão pedagógica dos códigos-fonte originais para estudantes de graduação em Computação.


## Sobre o Projeto
As implementações originais dos livros-texto frequentemente apresentam *code smells*, como identificadores pouco descritivos, ausência de modularização por meio de arquivos de cabeçalho e falta de padronização visual, que dificultam o aprendizado e o reuso em trabalhos práticos.

Para solucionar esses gargalos sem alterar o comportamento observável dos algoritmos, os códigos foram submetidos a um processo rigoroso de engenharia de software baseado em:

1. **Catálogo de Refatorações de Martin Fowler (2018):** Aplicação sistemática de técnicas como *Renomear Variável*, *Mudar Declaração de Função*, *Deslocar Instruções*, *Substituir Condicional Aninhada por Cláusulas de Guarda*, *Extrair Função* e *Remover Código Morto*.
2. **Encapsulamento com Tipos Abstratos de Dados (TADs):** Separação das definições de estruturas e protótipos de funções em arquivos de cabeçalho (`.h`), seguindo o padrão de desenvolvimento em C (Kernighan & Ritchie).
3. **Guia de Estilo Padronizado:**
   * Formatação estrutural no padrão **1TBS** (*One True Brace Style*).
   * Convenções de nomenclatura: `camelCase` para variáveis e funções, `PascalCase` para estruturas e tipos definidos, e `UPPER_SNAKE_CASE` para constantes e escopo global.
4. **Documentação Estruturada (Doxygen):** Inclusão de comentários padronizados nos arquivos `.h` descrevendo o propósito de cada TAD, função, parâmetros (`@param`) e retornos.

## Como o Projeto está Disponibilizado
O repositório está organizado conforme a divisão das disciplinas (**AEDS I** e **AEDS II**) e por categorias de algoritmos. Cada implementação possui sua própria pasta, contendo o arquivo de implementação (`.c`) e o respectivo arquivo de cabeçalho (`.h`).

A documentação dos códigos, gerada via *Doxygen*, pode ser acessada pelo link: [Documentação do Projeto](https://viniciusoliveira2004.github.io/refatoracao-codigos-AEDS).


### Algoritmos Contemplados (13 Implementações)
| Disciplina | Categoria | Algoritmo / Estrutura de Dados |
| :--- | :--- | :--- |
| **AEDS I** | Estruturas de Dados | Pilha, Fila, Lista Encadeada, Lista Arranjo |
| **AEDS I** | Algoritmos de Ordenação | Selection Sort, Insertion Sort, Shell Sort, Quick Sort, Heap Sort |
| **AEDS II** | Pesquisa em Memória Primária | Árvore Binária, Árvore Patrícia, Árvore SBB, Tabela Hash |

> **Nota sobre os Algoritmos de Ordenação:** Diferente da obra original (onde os métodos de ordenação compartilhavam um único arquivo), neste repositório cada algoritmo foi isolado em seu próprio diretório, acompanhado de suas estruturas de dados e função `main` para testes independentes.


## Como Compilar e Executar
Para compilar qualquer um dos algoritmos disponíveis, basta navegar até a pasta desejada e utilizar um compilador C padrão (como o `gcc`). Exemplo com a Tabela Hash:
```bash
cd aeds-II/hash
gcc hash.c -o hash
./hash
```

## Referências Principais
* **FOWLER, M.** *Refactoring: Improving the Design of Existing Code*. 2. ed. Boston: Addison-Wesley Professional, 2018.
* **ZIVIANI, N.** *Projeto de Algoritmos: Com Implementações em Pascal e C*. 3. ed. São Paulo: Cengage Learning, 2011.


## Autor
* **Vinicius Oliveira** — Universidade Federal de Viçosa - Campus Florestal (UFV - CAF)  
  Contato: `vinicius.oliveira3@ufv.br`
