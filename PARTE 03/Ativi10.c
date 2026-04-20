#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    int id;
    int urgencia;
    char tecnico[100];
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

void inicializar(Pilha* p) {
    p->topo = NULL;
}

void push(Pilha* p, int id, int urgencia, const char* tecnico) {
    No* novo = (No*) malloc(sizeof(No));
    
    if (novo == NULL) {
        printf("Erro: Falha de alocação de memória\n");
        return;
    }

    novo->id = id;
    novo->urgencia = urgencia;
    strncpy(novo->tecnico, tecnico, 99);
    novo->tecnico[99] = '\0';

    novo->prox = p->topo;
    p->topo = novo;
}

int pop(Pilha* p, No* dado) {
    if (p->topo == NULL) {
        return 0;
    }

    No* temp = p->topo;

    *dado = *temp;

    p->topo = temp->prox;
    free(temp);
    return 1;
}

void push_no(Pilha* p, No dado) {
    No* novo = (No*) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro: Falha de alocação de memória\n");
        return;
    }

    *novo = dado;
    novo->prox = p->topo;
    p->topo = novo;
}

void filtrar_urgencia5(Pilha* original, Pilha* prioridadeMax) {
    Pilha aux;
    inicializar(&aux);

    No temp;

    while (original->topo != NULL) {
        pop(original, &temp);

        if (temp.urgencia == 5) {
            push_no(prioridadeMax, temp);
        } else {
            push_no(&aux, temp);
        }
    }

    while (aux.topo != NULL) {
        pop(&aux, &temp);
        push_no(original, temp);
    }
}

void imprimir(Pilha* p) {
    No* atual = p->topo;

    while (atual != NULL) {
        printf("ID: %d | Urgência: %d | Técnico: %s\n",
               atual->id, atual->urgencia, atual->tecnico);
        atual = atual->prox;
    }
    printf("\n");
}

int main() {
    Pilha chamados, prioridade;
    inicializar(&chamados);
    inicializar(&prioridade);

    push(&chamados, 1, 3, "Ana");
    push(&chamados, 2, 5, "Carlos");
    push(&chamados, 3, 2, "Bruno");
    push(&chamados, 4, 5, "Maria");

    printf("Antes da triagem:\n");
    imprimir(&chamados);

    filtrar_urgencia5(&chamados, &prioridade);

    printf("Pilha original após triagem:\n");
    imprimir(&chamados);

    printf("Prioridade máxima (urgência 5):\n");
    imprimir(&prioridade);

    return 0;
}