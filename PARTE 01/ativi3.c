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

void limpar_pilha(Pilha* p) {
    if (p->topo == NULL) {
        printf("Pilha já está vazia\n");
        return;
    }

    size_t total = 0;
    No* atual = p->topo;

    while (atual != NULL) {
        No* temp = atual;
        atual = atual->prox;
        free(temp);
        total += sizeof(No);
    }

    p->topo = NULL;

    printf("Memória liberada: %zu bytes\n", total);
}

int main() {
    Pilha p;
    inicializar(&p);

    push(&p, "Ação 1");
    push(&p, "Ação 2");
    push(&p, "Ação 3");

    limpar_pilha(&p);

    return 0;
}