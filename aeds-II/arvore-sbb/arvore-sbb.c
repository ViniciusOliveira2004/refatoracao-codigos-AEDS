#include "arvore-sbb.h"

#define TRUE 1
#define FALSE 0
#define MAXIMO_ITEMS 10

void esqEsq(Apontador *subArvore) {
  Apontador auxiliar;
  auxiliar = (*subArvore)->esq;
  (*subArvore)->esq = auxiliar->dir;
  auxiliar->dir = *subArvore;
  auxiliar->inclinacaoEsq = Vertical;
  (*subArvore)->inclinacaoEsq = Vertical;
  *subArvore = auxiliar;
}

void esqDir(Apontador *subArvore) {
  Apontador auxiliar, auxiliar2;
  auxiliar = (*subArvore)->esq;
  auxiliar2 = auxiliar->dir;
  auxiliar->inclinacaoDir = Vertical;
  (*subArvore)->inclinacaoEsq = Vertical;
  auxiliar->dir = auxiliar2->esq;
  auxiliar2->esq = auxiliar;
  (*subArvore)->esq = auxiliar2->dir;
  auxiliar2->dir = *subArvore;
  *subArvore = auxiliar2;
}

void dirDir(Apontador *subArvore) {
  Apontador auxiliar;
  auxiliar = (*subArvore)->dir;
  (*subArvore)->dir = auxiliar->esq;
  auxiliar->esq = *subArvore;
  auxiliar->inclinacaoDir = Vertical;
  (*subArvore)->inclinacaoDir = Vertical;
  *subArvore = auxiliar;
}

void dirEsq(Apontador *subArvore) {
  Apontador auxiliar1, auxiliar2;
  auxiliar1 = (*subArvore)->dir;
  auxiliar2 = auxiliar1->esq;
  auxiliar1->inclinacaoEsq = Vertical;
  (*subArvore)->inclinacaoDir = Vertical;
  auxiliar1->esq = auxiliar2->dir;
  auxiliar2->dir = auxiliar1;
  (*subArvore)->dir = auxiliar2->esq;
  auxiliar2->esq = *subArvore;
  *subArvore = auxiliar2;
}

void insereRecursivo(Registro registro, Apontador *arvore, Inclinacao *inclinacao, short *fim) {
  if (*arvore == NULL) {
    *arvore = (Apontador)malloc(sizeof(No));
    *inclinacao = Horizontal;
    (*arvore)->registro = registro;
    (*arvore)->inclinacaoEsq = Vertical;
    (*arvore)->inclinacaoDir = Vertical;
    (*arvore)->esq = NULL;
    (*arvore)->dir = NULL;
    *fim = FALSE;
    return;
  }

  if (registro.chave < (*arvore)->registro.chave) {
    insereRecursivo(registro, &(*arvore)->esq, &(*arvore)->inclinacaoEsq, fim);

    if (*fim) {
      return;
    }

    if ((*arvore)->inclinacaoEsq != Horizontal) {
      *fim = TRUE;
      return;
    }
    if ((*arvore)->esq->inclinacaoEsq == Horizontal) {
      esqEsq(arvore);
      *inclinacao = Horizontal;
      return;
    }
    if ((*arvore)->esq->inclinacaoDir == Horizontal) {
      esqDir(arvore);
      *inclinacao = Horizontal;
    }
    return;
  }

  if (registro.chave <= (*arvore)->registro.chave) {
    printf("Erro: Chave ja esta na arvore\n");
    *fim = TRUE;
    return;
  }

  insereRecursivo(registro, &(*arvore)->dir, &(*arvore)->inclinacaoDir, fim);

  if (*fim) {
    return;
  }

  if ((*arvore)->inclinacaoDir != Horizontal) {
    *fim = TRUE;
    return;
  }
  if ((*arvore)->dir->inclinacaoDir == Horizontal) {
    dirDir(arvore);
    *inclinacao = Horizontal;
    return;
  }
  if ((*arvore)->dir->inclinacaoEsq == Horizontal) {
    dirEsq(arvore);
    *inclinacao = Horizontal;
  }
}

void insereRegistro(Registro registro, Apontador *arvore) {
  short fim;
  Inclinacao inclinacaoAtual;
  insereRecursivo(registro, arvore, &inclinacaoAtual, &fim);
}


void inicializaArvore(Apontador *arvore) {
  *arvore = NULL;
}

void rebalanceiaEsquerda(Apontador *subArvore, short *fim) {
  if ((*subArvore)->inclinacaoEsq == Horizontal) { 
    (*subArvore)->inclinacaoEsq = Vertical; 
    *fim = TRUE; 
    return; 
  }

  if ((*subArvore)->inclinacaoDir == Horizontal) { 
    Apontador auxiliar = (*subArvore)->dir; 
    (*subArvore)->dir = auxiliar->esq; 
    auxiliar->esq = *subArvore; 
    *subArvore = auxiliar;

    if ((*subArvore)->esq->dir->inclinacaoEsq == Horizontal) { 
      dirEsq(&(*subArvore)->esq); 
      (*subArvore)->inclinacaoEsq = Horizontal;

    } else if ((*subArvore)->esq->dir->inclinacaoDir == Horizontal) { 
      dirDir(&(*subArvore)->esq); 
      (*subArvore)->inclinacaoEsq = Horizontal; 
    }
    *fim = TRUE;
    return;
  }
  (*subArvore)->inclinacaoDir = Horizontal;

  if ((*subArvore)->dir->inclinacaoEsq == Horizontal) { 
    dirEsq(subArvore); 
    *fim = TRUE; 
    return; 
  }

  if ((*subArvore)->dir->inclinacaoDir == Horizontal) {  
    dirDir(subArvore); 
    *fim = TRUE; 
  }
} 

void rebalanceiaDireita(Apontador *subArvore, short *fim) {
  if ((*subArvore)->inclinacaoDir == Horizontal) { 
    (*subArvore)->inclinacaoDir = Vertical; 
    *fim = TRUE; 
    return; 
  }

  if ((*subArvore)->inclinacaoEsq == Horizontal) { 
    Apontador auxiliar = (*subArvore)->esq; 
    (*subArvore)->esq = auxiliar->dir; 
    auxiliar->dir = *subArvore; 
    *subArvore = auxiliar;

    if ((*subArvore)->dir->esq->inclinacaoDir == Horizontal) { 
      esqDir(&(*subArvore)->dir); 
      (*subArvore)->inclinacaoDir = Horizontal; 
    } 

    else if ((*subArvore)->dir->esq->inclinacaoEsq == Horizontal) { 
      esqEsq(&(*subArvore)->dir); 
      (*subArvore)->inclinacaoDir = Horizontal;
    }

    *fim = TRUE;
    return;
  }
  (*subArvore)->inclinacaoEsq = Horizontal;

  if ((*subArvore)->esq->inclinacaoDir == Horizontal) { 
    esqDir(subArvore); 
    *fim = TRUE; 
    return; 
  }

  if ((*subArvore)->esq->inclinacaoEsq == Horizontal) { 
    esqEsq(subArvore); 
    *fim = TRUE; 
  }
}  

void antecessor(Apontador noRemovido, Apontador *subArvoreEsquerda, short *Fim) {
  if ((*subArvoreEsquerda)->dir != NULL) {
    antecessor(noRemovido, &(*subArvoreEsquerda)->dir, Fim);
    if (!*Fim) {
      rebalanceiaDireita(subArvoreEsquerda, Fim);
    }
    return;
  }

  noRemovido->registro = (*subArvoreEsquerda)->registro;
  noRemovido = *subArvoreEsquerda;
  *subArvoreEsquerda = (*subArvoreEsquerda)->esq;
  free(noRemovido);

  if (*subArvoreEsquerda != NULL) {
    *Fim = TRUE;
  }
}

void retiraRecursivo(Registro registro, Apontador *arvore, short *fim) {
  if (*arvore == NULL) {
    printf("Chave nao esta na arvore\n");
    *fim = TRUE;
    return;
  }

  if (registro.chave < (*arvore)->registro.chave) {
    retiraRecursivo(registro, &(*arvore)->esq, fim);
    if (!*fim) {
      rebalanceiaEsquerda(arvore, fim);
    }
    return;
  }

  if (registro.chave > (*arvore)->registro.chave) {
    retiraRecursivo(registro, &(*arvore)->dir, fim);
    if (!*fim) {
      rebalanceiaDireita(arvore, fim);
    }
    return;
  }

  *fim = FALSE;
  No *auxiliar = *arvore;

  if (auxiliar->dir == NULL) {
    *arvore = auxiliar->esq;
    free(auxiliar);
    if (*arvore != NULL) {
      *fim = TRUE;
    }
    return;
  }

  if (auxiliar->esq == NULL) {
    *arvore = auxiliar->dir;
    free(auxiliar);
    if (*arvore != NULL) {
      *fim = TRUE;
    }
    return;
  }

  antecessor(auxiliar, &auxiliar->esq, fim);
  if (!*fim) {
    rebalanceiaEsquerda(arvore, fim);
  }
}

void retiraRegistro(Registro registro, Apontador *arvore) {
  short fim;
  retiraRecursivo(registro, arvore, &fim);
}

void buscaRegistro(Registro *registro, Apontador *arvore) {
  if (*arvore == NULL) {
    printf("Erro: Registro nao esta presente na arvore\n");
    return;
  }

  if (registro->chave < (*arvore)->registro.chave) {
    buscaRegistro(registro, &(*arvore)->esq);
    return;
  }

  if (registro->chave > (*arvore)->registro.chave) {
    buscaRegistro(registro, &(*arvore)->dir);
  } else {
    *registro = (*arvore)->registro;
  }
}

void verificaNivelFolhas(Apontador arvore, int nivel, int *nivelFolhas, short *primeiraFolha) {
  if (arvore == NULL) {
    return;
  }

  if (*primeiraFolha) {
    if (*nivelFolhas < nivel) {
      *nivelFolhas = nivel;
    }
  }

  if (arvore->esq == NULL && arvore->dir == NULL) {
    if (*primeiraFolha == TRUE) {
      *primeiraFolha = FALSE;
    } else {
      if (nivel != *nivelFolhas) {
        printf("Erro: Folhas em niveis diferentes\n");
        exit(1);
      }
    }
  }

  if (arvore->inclinacaoEsq == Horizontal) {
    verificaNivelFolhas(arvore->esq, nivel, nivelFolhas, primeiraFolha);
  } else {
    verificaNivelFolhas(arvore->esq, nivel + 1, nivelFolhas, primeiraFolha);
  }

  if (arvore->inclinacaoDir == Horizontal) {
    verificaNivelFolhas(arvore->dir, nivel, nivelFolhas, primeiraFolha);
  } else {
    verificaNivelFolhas(arvore->dir, nivel + 1, nivelFolhas, primeiraFolha);
  }
}

void verificaOrdem(Apontador arvore, int *nivelFolhas, short *primeiraFolha) {
  if (arvore == NULL) {
    return;
  }

  if (arvore->esq != NULL) {
    if (arvore->registro.chave < arvore->esq->registro.chave) {
      printf("Erro: %d < que filho a esquerda \n", arvore->registro.chave);
      exit(1);
    }
    verificaOrdem(arvore->esq, nivelFolhas, primeiraFolha);
  }

  if (arvore->dir == NULL) {
    return;
  }

  if (arvore->registro.chave > arvore->dir->registro.chave) {
    printf("Erro: %d > que filho a direita \n", arvore->registro.chave);
    exit(1);
  }

  verificaOrdem(arvore->dir, nivelFolhas, primeiraFolha);
}

void validaArvore(Apontador arvore) {
  int nivelFolhas = 0;
  short primeiraFolha = TRUE;
  verificaNivelFolhas(arvore, 1, &nivelFolhas, &primeiraFolha);
  verificaOrdem(arvore, &nivelFolhas, &primeiraFolha);
}

double gerarNumeroAleatorio() {
  double resultado = (double)rand() / RAND_MAX;
  if (resultado > 1.0) {
    resultado = 1.0;
  }
  return resultado;
}

void gerarPermutacao(int *vetor, int tamanho) {
  for (int i = tamanho; i >= 1; i--) {
    int j = (int)(i * gerarNumeroAleatorio() + 1);
    int b = vetor[i - 1];
    vetor[i - 1] = vetor[j - 1];
    vetor[j - 1] = b;
  }
}

int main(int argc, char *argv[]) {
  struct timeval semente;
  gettimeofday(&semente, NULL);
  srand((int)(semente.tv_sec + 1000000 * semente.tv_usec));

  int vetor[MAXIMO_ITEMS];
  for (int i = 1; i <= MAXIMO_ITEMS; i++) {
    vetor[i - 1] = i;
  }
  gerarPermutacao(vetor, MAXIMO_ITEMS);

  /* Insere cada chave na arvore e testa sua integridade apos cada inserção */
  Apontador arvore;
  Registro registro;
  inicializaArvore(&arvore);
  for (int i = 1; i <= MAXIMO_ITEMS; i++) {
    registro.chave = vetor[i - 1];
    insereRegistro(registro, &arvore);
    printf("Inseriu chave: %d\n", registro.chave);
    validaArvore(arvore);
  }

  /* Retira uma chave aleatoriamente e realiza várias pesquisas */
  for (int i = 1; i <= MAXIMO_ITEMS; i++) {
    int k = 1 + (int)((float)MAXIMO_ITEMS * rand() / (RAND_MAX + 1.0));
    int n = vetor[k - 1];
    registro.chave = n;
    retiraRegistro(registro, &arvore);
    validaArvore(arvore);
    printf("Retirou chave: %d\n", registro.chave);

    for (int j = 1; j <= MAXIMO_ITEMS; j++) {
      registro.chave = vetor[(int)((float)MAXIMO_ITEMS * rand() / (RAND_MAX + 1.0))];
      if (registro.chave != n) {
        printf("Pesquisando chave: %d\n", registro.chave);
        buscaRegistro(&registro, &arvore);
      }
    }

    registro.chave = n;
    insereRegistro(registro, &arvore);
    printf("Inseriu chave: %d\n", registro.chave);
    validaArvore(arvore);
  }

  /* Retira a raiz da arvore até que ela fique vazia */
  for (int i = 1; i <= MAXIMO_ITEMS; i++) {
    registro.chave = arvore->registro.chave;
    retiraRegistro(registro, &arvore);
    validaArvore(arvore);
    printf("Retirou chave: %d\n", registro.chave);
  }

  return 0;
}