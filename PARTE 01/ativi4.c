#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char texto[100];
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

void inicializar(Pilha* p) {
    p->topo = NULL;
}

void push(Pilha* p, const char* texto) {
    No* novo = (No*) malloc(sizeof(No));
    
    if (novo == NULL) {
        printf("Erro: Falha de alocação de memória\n");
        return;
    }

    strncpy(novo->texto, texto, 99);
    novo->texto[99] = '\0';

    novo->prox = p->topo;
    p->topo = novo;
}

int count(Pilha* p) {
    int total = 0;
    No* atual = p->topo;

    while (atual != NULL) {
        total++;
        atual = atual->prox;
    }

    return total;
}

int main() {
    Pilha p;
    inicializar(&p);

    push(&p, "Caixa 1");
    push(&p, "Caixa 2");
    push(&p, "Caixa 3");

    int quantidade = count(&p);
    printf("Total de elementos na pilha: %d\n", quantidade);

    return 0;
}