#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char caractere;
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

void inicializar(Pilha* p) {
    p->topo = NULL;
}

void push(Pilha* p, char c) {
    No* novo = (No*) malloc(sizeof(No));
    
    if (novo == NULL) {
        printf("Erro: Falha de alocação de memória\n");
        return;
    }

    novo->caractere = c;
    novo->prox = p->topo;
    p->topo = novo;
}

int pop(Pilha* p, char* c) {
    if (p->topo == NULL) {
        return 0;
    }

    No* temp = p->topo;
    *c = temp->caractere;
    p->topo = temp->prox;
    free(temp);
    return 1;
}

int main() {
    Pilha p;
    inicializar(&p);

    char texto[200];
    char resultado[200];
    int i = 0;

    printf("Digite uma mensagem: ");
    fgets(texto, 200, stdin);

    texto[strcspn(texto, "\n")] = '\0';

    for (i = 0; texto[i] != '\0'; i++) {
        push(&p, texto[i]);
    }

    i = 0;
    char c;

    while (pop(&p, &c)) {
        resultado[i++] = c;
    }

    resultado[i] = '\0';

    printf("Mensagem invertida: %s\n", resultado);

    return 0;
}