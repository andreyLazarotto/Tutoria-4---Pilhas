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

void pop(Pilha* p) {
    if (p->topo == NULL) {
        printf("Erro: Não há ações para desfazer\n");
        return;
    }

    No* temp = p->topo;
    printf("Desfeito: %s\n", temp->texto);

    p->topo = temp->prox;
    free(temp);
}

void imprimir(Pilha* p) {
    No* atual = p->topo;
    printf("\n--- Pilha ---\n");
    
    while (atual != NULL) {
        printf("%s\n", atual->texto);
        atual = atual->prox;
    }
    
    printf("-------------\n");
}

int main() {
    Pilha p;
    inicializar(&p);

    push(&p, "Digitou: Olá");
    push(&p, "Digitou: Mundo");
    push(&p, "Apagou: Mundo");

    imprimir(&p);

    pop(&p);
    pop(&p);
    pop(&p);
    pop(&p);

    return 0;
}