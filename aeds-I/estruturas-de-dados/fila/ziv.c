#include <stdlib.h>
#include <sys/time.h>
#include <stdio.h>

#define MAXIMO 10

typedef struct TipoCelula *TipoApontador;
typedef int TipoChave;
typedef struct TipoItem {
 TipoChave Chave;
 /* outros componentes */
} TipoItem;

typedef struct TipoCelula {
    TipoItem Item;
    TipoApontador Prox;
} TipoCelula;
typedef struct TipoFila {
    TipoApontador Frente, Tras;
} TipoFila;

void FFVazia(TipoFila *Fila)
{ Fila->Frente = (TipoApontador) malloc(sizeof(TipoCelula));
  Fila->Tras = Fila->Frente;
  Fila->Frente->Prox = NULL;
}

int Vazia(TipoFila Fila)
{ return (Fila.Frente == Fila.Tras); }

void Enfileira(TipoItem x, TipoFila *Fila)
{ Fila->Tras->Prox = (TipoApontador) malloc(sizeof(TipoCelula));
  Fila->Tras = Fila->Tras->Prox;
  Fila->Tras->Item = x;
  Fila->Tras->Prox = NULL;
}

void Desenfileira(TipoFila *Fila, TipoItem *Item)
{ TipoApontador q;
  if (Vazia(*Fila)) { printf("Erro fila esta vazia\n"); return; }
  q = Fila->Frente;
  Fila->Frente = Fila->Frente->Prox;
  *Item = Fila->Frente->Item;
  free(q);
}

int main(int argc, char *argv[]) { 
    int vetor[MAXIMO];
    int j, k, n;

    // Gera uma permutacao aleatoria de chaves entre 1 e MAXIMO
    struct timeval semente;
    gettimeofday(&semente, NULL);
    srand((unsigned int) semente.tv_usec);
    for(int i = 0; i < MAXIMO; i++) { vetor[i] = i + 1;}
    for(int i = 0; i < MAXIMO; i++) { 
        k =  (int) (10.0 * rand()/(RAND_MAX + 1.0));
        j =  (int) (10.0 * rand()/(RAND_MAX + 1.0));
        n = vetor[k];
        vetor[k] = vetor[j];
        vetor[j] = n;
    }

    // Insere cada chave na lista
    TipoItem item;
    TipoFila fila;
    FFVazia(&fila);
    for (int i = 0;i < MAXIMO; i++) { 
        item.Chave = vetor[i];
        Enfileira(item, &fila);
        printf("Enfileirou: %d \n", item.Chave);
    }

    // Desenfileira cada chave
    for (int i = 0;i < MAXIMO; i++) { 
        Desenfileira(&fila, &item);
        printf("Desenfileirou: %d \n", item.Chave);
    }

    return 0;
}