#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef LISTA_ARRANJO_H
#define LISTA_ARRANJO_H

#define INICIO_ARRANJO 1 // Define o índice inicial do arranjo

#define MAX_TAM 1000 // Define o tamanho máximo do arranjo

// Tipo de dado para a chave
typedef int Chave; 

// Tipo de dado para o índice do arranjo
typedef int Apontador; 

// Estrutura de um item do arranjo, contendo uma chave
typedef struct { 
  Chave chave;
} Item; 

// Estrutura de dados da lista, contendo um arranjo de itens e os índices do primeiro e último elementos
typedef struct {
  Item item[MAX_TAM];
  Apontador primeiro, ultimo;
} Lista;

/** Inicializa a lista como vazia, definindo o primeiro e último elementos para o início do arranjo.
 *  @param lista Ponteiro para a lista que será inicializada */
void inicializaListaVazia(Lista *lista);

/** Verifica se a lista está vazia, comparando o ponteiro do primeiro elemento com o ponteiro do último elemento.
 *  @param lista A lista que será verificada
 *  @return 1 se a lista estiver vazia, 0 caso contrário */
int listaEVazia(Lista lista);

/** Insere um item na lista.
 *  @param item O item a ser inserido
 *  @param lista Ponteiro para a lista onde o item será inserido */
void insereItem(Item item, Lista *lista);

/** Retira um item da lista.
 *  @param indice O índice do item a ser retirado
 *  @param lista Ponteiro para a lista de onde o item será retirado
 *  @param item Ponteiro para armazenar o item retirado */
void retiraItem(Apontador indice, Lista *lista, Item *item);

/** Imprime os elementos da lista.
 *  @param lista A lista que será impressa */
void imprimeLista(Lista lista);

#endif