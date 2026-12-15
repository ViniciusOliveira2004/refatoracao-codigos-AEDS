#include "lista-arranjo.h"

void inicializaListaVazia(Lista *lista) { 
    lista->primeiro = 0;
    lista->ultimo = lista->primeiro;
}

int listaEVazia(Lista lista) { 
    return lista.primeiro == lista.ultimo;
}

void insereItem(Item item, Lista *lista) { 
    if (lista->ultimo >= MAX_TAM) {
        printf("Lista esta cheia\n");
        return;
    }

    lista->item[lista->ultimo] = item;
    lista->ultimo++;
}

void retiraItem(Apontador indice, Lista *lista, Item *item) { 
    if (listaEVazia(*lista) || indice >= lista->ultimo) { 
        printf(" Erro Posicao nao existe\n");
        return;
    }

    *item = lista->item[indice];
    lista->ultimo--;

    for(int i = indice; i < lista->ultimo; i++) {
        lista->item[i] = lista->item[i + 1];
    }
}

void imprimeLista(Lista lista) {
    for(int i = lista.primeiro; i < lista.ultimo; i++) {
        printf("%d\n", lista.item[i].chave);
    }
}

int main(int argc, char *argv[]) { 
    int vetor[MAX_TAM];
    int tamanhoVetor = 10;
    
    // Inicializa o vetor com valores de 1 a tamanhoVetor
    for(int i = 0; i < tamanhoVetor; i++) {
        vetor[i] = i + 1;
    }

    struct timeval semente;
    gettimeofday(&semente, NULL);
    srand((unsigned int) semente.tv_usec);
    // Gera uma permutacao aleatoria de chaves entre 1 e tamanhoVetor
    for(int i = 0; i < tamanhoVetor; i++) { 
        int k =  (int)(10.0 * rand() / (RAND_MAX + 1.0));
        int j =  (int)(10.0 * rand() / (RAND_MAX + 1.0));
        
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
        int chave = (int) (lista.ultimo * rand() / (RAND_MAX + 1.0));

        // Retira chave apontada
        retiraItem(chave, &lista, &item);
        printf("Retirou: %d\n", item.chave);
    }
    imprimeLista (lista);

    return 0;
}