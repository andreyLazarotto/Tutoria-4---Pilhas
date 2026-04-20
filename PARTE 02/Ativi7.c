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

int main() {
    Pilha p;
    inicializar(&p);

    int numero;

    printf("Digite um número decimal: ");
    scanf("%d", &numero);

    if (numero == 0) {
        printf("Binário: 0\n");
        return 0;
    }

    while (numero > 0) {
        push(&p, numero % 2);
        numero /= 2;
    }

    printf("Binário: ");
    int bit;

    while (pop(&p, &bit)) {
        printf("%d", bit);
    }

    printf("\n");

    return 0;
}