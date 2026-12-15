#include "lista-arranjo.h"

void inicializaListaVazia(Lista *lista) { 
    lista->primeiro = INICIO_ARRANJO;
    lista->ultimo = lista->primeiro;
}

int listaEVazia(Lista lista) { 
    return lista.primeiro == lista.ultimo;
}

void insereItem(Item item, Lista *lista) { 
    if (lista->ultimo > MAX_TAM) {
        printf("Lista esta cheia\n");
        return;
    }

    lista->item[lista->ultimo - 1] = item;
    lista->ultimo++;
}

void retiraItem(Apontador indice, Lista *lista, Item *item) { 
    if (listaEVazia(*lista) || indice >= lista->ultimo) { 
        printf(" Erro Posicao nao existe\n");
        return;
    }

    *item = lista->item[indice - 1];
    lista->ultimo--;

    for(int i = indice; i < lista->ultimo; i++) {
        lista->item[i - 1] = lista->item[i];
    }
}

void imprimeLista(Lista lista) {
    for(int i = lista.primeiro - 1; i <= (lista.ultimo - 2); i++) {
        printf("%d\n", lista.item[i].chave);
    }
}

int main(int argc, char *argv[]) { 
    int vetor[MAX_TAM];
    int tamanhoVetor = 10;
    // Gera uma permutacao aleatoria de chaves entre 1 e max
    for(int i = 0; i < tamanhoVetor; i++) {
        vetor[i] = i + 1;
    }

    struct timeval semente;
    gettimeofday(&semente, NULL);
    srand((unsigned int) semente.tv_usec);
    for(int i = 0; i < tamanhoVetor; i++) { 
        int k =  (int) (10.0 * rand()/(RAND_MAX + 1.0));
        int j =  (int) (10.0 * rand()/(RAND_MAX + 1.0));
        int n = vetor[k];
        vetor[k] = vetor[j];
        vetor[j] = n;
    }

    Lista lista;
    Item item;
    inicializaListaVazia(&lista);
    /*Insere cada chave na lista */
    for (int i = 0; i < tamanhoVetor; i++) { 
        item.chave = vetor[i];
        insereItem(item, &lista);
        printf("Inseriu: %d \n", item.chave);
    }
    imprimeLista(lista);

    // Retira cada chave da lista
    for(int i = 0; i < tamanhoVetor; i++) { 
        // Escolhe uma chave aleatoriamente
        int j = (int) ((lista.ultimo - 1) * rand() / (RAND_MAX + 1.0));

        // Retira chave apontada
        retiraItem(j, &lista, &item);
        printf("Retirou: %d\n", item.chave);
    }

    imprimeLista (lista);

    return 0;
}