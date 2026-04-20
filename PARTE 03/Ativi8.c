#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char simbolo;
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

    novo->simbolo = c;
    novo->prox = p->topo;
    p->topo = novo;
}

int pop(Pilha* p, char* c) {
    if (p->topo == NULL) {
        return 0;
    }

    No* temp = p->topo;
    *c = temp->simbolo;
    p->topo = temp->prox;
    free(temp);
    return 1;
}

int corresponde(char abre, char fecha) {
    return (abre == '(' && fecha == ')') ||
           (abre == '[' && fecha == ']') ||
           (abre == '{' && fecha == '}');
}

int validar_expressao(const char* expr) {
    Pilha p;
    inicializar(&p);

    char topo;

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];

        if (c == '(' || c == '[' || c == '{') {
            push(&p, c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (!pop(&p, &topo)) {
                return 0;
            }

            if (!corresponde(topo, c)) {
                return 0;
            }
        }
    }

    return (p.topo == NULL);
}

int main() {
    char expressao[200];

    printf("Digite a expressão: ");
    fgets(expressao, 200, stdin);

    expressao[strcspn(expressao, "\n")] = '\0';

    if (validar_expressao(expressao)) {
        printf("Expressão válida\n");
    } else {
        printf("Expressão inválida\n");
    }

    return 0;
}