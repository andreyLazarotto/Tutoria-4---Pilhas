#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

void inicializar(Pilha* p) {
    p->topo = NULL;
}

void push(Pilha* p, int valor) {
    No* novo = (No*) malloc(sizeof(No));
    
    if (novo == NULL) {
        printf("Erro: Falha de alocação de memória\n");
        return;
    }

    novo->valor = valor;
    novo->prox = p->topo;
    p->topo = novo;
}

int pop(Pilha* p, int* valor) {
    if (p->topo == NULL) {
        return 0;
    }

    No* temp = p->topo;
    *valor = temp->valor;
    p->topo = temp->prox;
    free(temp);
    return 1;
}

int peek(Pilha* p, int* valor) {
    if (p->topo == NULL) {
        return 0;
    }

    *valor = p->topo->valor;
    return 1;
}

void ordenar_pilha(Pilha* p) {
    Pilha aux;
    inicializar(&aux);

    int temp, topoAux;

    while (p->topo != NULL) {
        pop(p, &temp);

        while (peek(&aux, &topoAux) && topoAux > temp) {
            int valor;
            pop(&aux, &valor);
            push(p, valor);
        }

        push(&aux, temp);
    }

    while (aux.topo != NULL) {
        int valor;
        pop(&aux, &valor);
        push(p, valor);
    }
}

void imprimir(Pilha* p) {
    No* atual = p->topo;
    printf("Pilha: ");
    while (atual != NULL) {
        printf("%d ", atual->valor);
        atual = atual->prox;
    }
    printf("\n");
}

int main() {
    Pilha p;
    inicializar(&p);

    push(&p, 30);
    push(&p, 10);
    push(&p, 50);
    push(&p, 20);

    printf("Antes da ordenação:\n");
    imprimir(&p);

    ordenar_pilha(&p);

    printf("Depois da ordenação (menor no topo):\n");
    imprimir(&p);

    return 0;
}