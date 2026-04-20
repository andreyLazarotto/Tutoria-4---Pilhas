#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char url[100];
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

void inicializar(Pilha* p) {
    p->topo = NULL;
}

void push(Pilha* p, const char* url) {
    No* novo = (No*) malloc(sizeof(No));
    
    if (novo == NULL) {
        printf("Erro: Falha de alocação de memória\n");
        return;
    }

    strncpy(novo->url, url, 99);
    novo->url[99] = '\0';

    novo->prox = p->topo;
    p->topo = novo;
}

void pop(Pilha* p) {
    if (p->topo == NULL) {
        printf("Erro: Histórico vazio\n");
        return;
    }

    No* temp = p->topo;
    p->topo = temp->prox;
    free(temp);
}

void peek(Pilha* p) {
    if (p->topo == NULL) {
        printf("Erro: Histórico vazio\n");
        return;
    }

    printf("Página atual: %s\n", p->topo->url);
}

int main() {
    Pilha p;
    inicializar(&p);

    int opcao;
    char url[100];

    do {
        printf("\n1 - Visitar URL\n");
        printf("2 - Voltar (pop)\n");
        printf("3 - Página atual (peek)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                printf("Digite a URL: ");
                fgets(url, 100, stdin);
                url[strcspn(url, "\n")] = '\0';
                push(&p, url);
                break;
            case 2:
                pop(&p);
                break;
            case 3:
                peek(&p);
                break;
        }

    } while(opcao != 0);

    return 0;
}