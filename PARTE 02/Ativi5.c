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

int pop(Pilha* p, char* texto) {
    if (p->topo == NULL) {
        return 0;
    }

    No* temp = p->topo;
    strcpy(texto, temp->texto);
    p->topo = temp->prox;
    free(temp);
    return 1;
}

int comparar_pilhas(Pilha* p1, Pilha* p2) {
    Pilha aux1, aux2;
    inicializar(&aux1);
    inicializar(&aux2);

    char t1[100], t2[100];
    int iguais = 1;

    while (p1->topo != NULL && p2->topo != NULL) {
        pop(p1, t1);
        pop(p2, t2);

        if (strcmp(t1, t2) != 0) {
            iguais = 0;
        }

        push(&aux1, t1);
        push(&aux2, t2);
    }

    if (p1->topo != NULL || p2->topo != NULL) {
        iguais = 0;
    }

    while (aux1.topo != NULL) {
        pop(&aux1, t1);
        push(p1, t1);
    }

    while (aux2.topo != NULL) {
        pop(&aux2, t2);
        push(p2, t2);
    }

    return iguais;
}

int main() {
    Pilha p1, p2;
    inicializar(&p1);
    inicializar(&p2);

    push(&p1, "Log1");
    push(&p1, "Log2");
    push(&p1, "Log3");

    push(&p2, "Log1");
    push(&p2, "Log2");
    push(&p2, "Log3");

    if (comparar_pilhas(&p1, &p2)) {
        printf("As pilhas são iguais\n");
    } else {
        printf("As pilhas são diferentes\n");
    }

    return 0;
}