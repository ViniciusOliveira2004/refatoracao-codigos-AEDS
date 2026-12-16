#include "hash.h"

short listaEVazia(Lista lista) { 
    return lista.primeiro == lista.ultimo; 
}

void inicializaLista(Lista *lista) {
    lista->primeiro = (Celula *)malloc(sizeof(Celula));
    lista->ultimo = lista->primeiro; 
    lista->primeiro->prox = NULL;
}  

void inicializaHash(Hash tabela) { 
    for (int i = 0; i < TAMANHO_HASH; i++) {
        inicializaLista(&tabela[i]);
    }
}

Indice hash(Chave chave, Pesos pesos) { 
    unsigned int soma = 0; 
    int tamanhoChave = strlen(chave);
    for (int i = 0; i < tamanhoChave; i++) {
        soma += pesos[i][(unsigned int)chave[i]];
    }
    return (soma % TAMANHO_HASH);
}

Apontador pesquisaChave(Chave chave, Pesos pesos, Hash tabela) { 
    Indice i = hash(chave, pesos);
    if (listaEVazia(tabela[i])) { 
        return NULL;  // Pesquisa sem sucesso
    } 
    // Apontador de retorno aponta para o item anterior da lista
    Apontador apontador = tabela[i].primeiro; 
    while (apontador->prox->prox != NULL && strncmp(chave, apontador->prox->registro.chave, sizeof(Chave))) {
        apontador = apontador->prox;
    }

    if (!strncmp(chave, apontador->prox->registro.chave, sizeof(Chave))) {
        return apontador;
    }

    return NULL; // Pesquisa sem sucesso
}

void insereItemLista(Registro registro, Lista *lista) { 
    lista->ultimo->prox = (Celula *)malloc(sizeof(Celula));
    lista->ultimo = lista->ultimo->prox; 
    lista->ultimo->registro = registro;
    lista->ultimo->prox = NULL;
}  

void insereItem(Registro registro, Pesos pesos, Hash tabela) { 
    if (pesquisaChave(registro.chave, pesos, tabela) == NULL) {
        insereItemLista(registro, &tabela[hash(registro.chave, pesos)]);
    } else {
        printf("Registro ja esta presente\n");
    }
} 

void retiraItemLista(Apontador anterior, Lista *lista, Registro *registro) {
    if (listaEVazia(*lista) || anterior == NULL || anterior->prox == NULL) { 
        printf(" Erro: Lista vazia ou posicao nao existe\n");
        return;
    }

    Apontador noRemovido; // Ponteiro para o nó que será removido
    
    noRemovido = anterior->prox; 
    *registro = noRemovido->registro; 
    anterior->prox = noRemovido->prox;
    if (anterior->prox == NULL) {
        lista->ultimo = anterior;
    }
    free(noRemovido);
}

void retiraItem(Registro registro, Pesos pesos, Hash tabela){ 
    Apontador apontador = pesquisaChave(registro.chave, pesos, tabela);

    if (apontador == NULL) {
        printf("Registro nao esta presente\n");
    } else {
        retiraItemLista(apontador, &tabela[hash(registro.chave, pesos)], &registro);
    }
}

void geraPesos(Pesos pesos) { 
    struct timeval semente;

    gettimeofday(&semente, NULL); // Utilizar o tempo como semente para a funcao srand()
    srand((int)(semente.tv_sec + 1000000 * semente.tv_usec));

    for (int i = 0; i < TAMANHO_CHAVE; i++) {
        for (int j = 0; j < TAMANHO_ALFABETO; j++) {
            pesos[i][j] = 1 + (int)(10000.0 * rand() / (RAND_MAX + 1.0));
        }
    }
}

void imprimeLista(Lista lista) { 
    Apontador auxiliar = lista.primeiro->prox;
    while (auxiliar != NULL) { 
        printf("%.*s ", TAMANHO_CHAVE, auxiliar->registro.chave);
        auxiliar = auxiliar->prox;
    }
}

void imprimeTabela(Hash tabela) {
    for (int i = 0; i < TAMANHO_HASH; i++) { 
        printf("%d: ", i);
        if (!listaEVazia(tabela[i])){
            imprimeLista(tabela[i]);
        }
        putchar('\n');
    }
} 

void lerPalavra(char *string, int tamanho) { 
    char caractere; 
    int j = 0;
    
    fflush(stdin);

    while (((caractere = getchar()) != '\n') && j < tamanho - 1) {
        string[j++] = caractere;
    }
    string[j] = '\0';

    while (caractere != '\n') { 
        caractere = getchar();
    }

    for(int i = j - 1; (i >= 0 && string[i] == ' '); i--) { 
        string[i] = '\0';
    }
}

int main(int argc, char *argv[]) {
    Hash tabela;
    Registro registro;
    Pesos pesos;
    inicializaHash(tabela);
    geraPesos(pesos);

    lerPalavra(registro.chave, TAMANHO_CHAVE);
    while (strcmp(registro.chave, "aaaaaa") != 0) { 
        insereItem(registro, pesos, tabela);
        lerPalavra(registro.chave,TAMANHO_CHAVE);
    }

    printf("Tabela apos insercao:\n");
    imprimeTabela(tabela);

    printf("Pesquisar :  ");
    lerPalavra(registro.chave, TAMANHO_CHAVE);
    while (strcmp(registro.chave, "aaaaaa") != 0) { 
        Apontador apontador = pesquisaChave(registro.chave, pesos, tabela);
        if (apontador == NULL) { 
            printf("Pesquisa sem sucesso \n");
        } else {
            printf("Pesquisa com sucesso \n");
        }
        printf("Pesquisar :  ");
        lerPalavra(registro.chave, TAMANHO_CHAVE);
    }

    printf("Retirar seguintes chaves:\n");
    lerPalavra(registro.chave, TAMANHO_CHAVE);
    while (strcmp(registro.chave, "aaaaaa") != 0) { 
        retiraItem(registro, pesos, tabela);
        lerPalavra(registro.chave, TAMANHO_CHAVE);
    }

    printf("Tabela apos retiradas:\n");
    imprimeTabela(tabela);

    printf("Inserir de novo os elementos seguintes:\n");
    lerPalavra(registro.chave, TAMANHO_CHAVE);
    while (strcmp(registro.chave, "aaaaaa") != 0) { 
        insereItem(registro, pesos, tabela);
        lerPalavra(registro.chave,TAMANHO_CHAVE);
    }

    printf("Tabela apos novas insercoes:\n");
    imprimeTabela(tabela);
    return 0;
} 
