#include <sys/time.h>
#include <stdlib.h>
#include <stdio.h>

#ifndef ARVORE_SBB_H
#define ARVORE_SBB_H

#define TRUE 1
#define FALSE 0
#define MAXIMO_ITEMS 10 // Numero máximo de itens que podem ser inseridos na árvore SBB

typedef int Chave; // Tipo de dado para a chave

typedef struct Registro {
  Chave chave;
} Registro; // Tipo de dado para um registro na árvore SBB

typedef enum {
  Vertical,
  Horizontal
} Inclinacao; // Tipo de dado para a inclinação dos nós na árvore SBB

typedef struct No *Apontador; // Tipo de dado para um ponteiro para um nó da árvore SBB

typedef struct No {
  Registro registro;
  Apontador esq, dir;
  Inclinacao inclinacaoEsq, inclinacaoDir;
} No; // Tipo de dado para um nó da árvore SBB

/** Rotaciona a subárvore quando o caso é esquerda-esquerda.
 * @param subArvore Ponteiro para a raiz da subárvore desbalanceada. */
void esqEsq(Apontador *subArvore);

/** Rotaciona a subárvore quando o caso é esquerda-direita.
 * @param subArvore Ponteiro para a raiz da subárvore desbalanceada. */
void esqDir(Apontador *subArvore);

/** Rotaciona a subárvore quando o caso é direita-direita.
 * @param subArvore Ponteiro para a raiz da subárvore desbalanceada. */
void dirDir(Apontador *subArvore);

/** Rotaciona a subárvore quando o caso é direita-esquerda.
 * @param subArvore Ponteiro para a raiz da subárvore desbalanceada. */
void dirEsq(Apontador *subArvore);

/** Insere uma chave recursivamente na árvore SBB, reaplicando o equilíbrio quando necessário.
 * @param registro Registro a ser inserido.
 * @param arvore Ponteiro para a raiz da árvore.
 * @param inclinacao Indicador da inclinação atual da subárvore.
 * @param fim Flag que indica se a inserção terminou ou se a árvore foi reequilibrada. */
void insereRecursivo(Registro registro, Apontador *arvore, Inclinacao *inclinacao, short *fim);

/** Encapsula a inserção recursiva e expõe uma interface simples para o restante do programa.
 * @param registro Registro a ser inserido.
 * @param arvore Ponteiro para a raiz da árvore.*/
void insereRegistro(Registro registro, Apontador *arvore);

/** Inicializa a árvore como vazia.
 * @param arvore Ponteiro para a raiz da árvore.*/
void inicializaArvore(Apontador *arvore);

/** Reequilibra a subárvore após uma remoção em um ramo esquerdo.
 * @param subArvore Ponteiro para a raiz da subárvore afetada.
 * @param fim Flag de controle da remoção.*/
void rebalanceiaEsquerda(Apontador *subArvore, short *fim);

/** Reequilibra a subárvore após uma remoção em um ramo direito.
 * @param subArvore Ponteiro para a raiz da subárvore afetada.
 * @param fim Flag de controle da remoção.*/
void rebalanceiaDireita(Apontador *subArvore, short *fim);

/** Busca o antecessor em ordem da subárvore esquerda para substituir o nó removido.
 * @param noRemovido Ponteiro para o nó que será substituído.
 * @param subArvoreEsquerda Ponteiro para a raiz da subárvore esquerda.
 * @param Fim Flag de controle da operação de remoção.*/
void antecessor(Apontador noRemovido, Apontador *subArvoreEsquerda, short *Fim);

/** Remove recursivamente uma chave da árvore, reaplicando o equilíbrio quando necessário.
 * @param registro Registro a ser removido.
 * @param arvore Ponteiro para a raiz da árvore.
 * @param fim Flag de controle da remoção.*/
void retiraRecursivo(Registro registro, Apontador *arvore, short *fim);

/** Interface pública para remoção de uma chave da árvore SBB.
 * @param registro Registro a ser removido.
 * @param arvore Ponteiro para a raiz da árvore.*/
void retiraRegistro(Registro registro, Apontador *arvore);

/** Pesquisa uma chave na árvore e retorna o registro correspondente.
 * @param registro Ponteiro para o registro a ser localizado.
 * @param arvore Ponteiro para a raiz da árvore.*/
void buscaRegistro(Registro *registro, Apontador *arvore);

/** Verifica se todas as folhas da árvore possuem o mesmo nível.
 * @param arvore Ponteiro para a raiz da árvore.
 * @param nivel Nível atual da chamada recursiva.
 * @param nivelFolhas Ponteiro para o nível da primeira folha encontrada.
 * @param primeiraFolha Flag que indica se a primeira folha ainda não foi registrada.*/
void verificaNivelFolhas(Apontador arvore, int nivel, int *nivelFolhas, short *primeiraFolha);

/** Verifica a ordem das chaves da árvore para garantir que ela continue sendo uma BST.
 * @param arvore Ponteiro para a raiz da árvore.
 * @param nivelFolhas Ponteiro para o nível da folha mais profunda.
 * @param primeiraFolha Flag que indica se a primeira folha ainda não foi registrada.*/
void verificaOrdem(Apontador arvore, int *nivelFolhas, short *primeiraFolha);

/** Executa a validação completa da árvore SBB.
 * @param arvore Ponteiro para a raiz da árvore.*/
void validaArvore(Apontador arvore);

/** Gera um número aleatório entre 0 e 1.
 *  @return Um número aleatório do tipo double */
double gerarNumeroAleatorio();

// Trocou int por Indice e no j também
/** Gera uma permutação aleatória do vetor.
 *  @param vetor O vetor a ser permutado
 *  @param tamanho O número de elementos no vetor */
void gerarPermutacao(int *vetor, int tamanho);

#endif