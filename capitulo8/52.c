#include <stdio.h>
#include <stdlib.h>

struct No {
    int dado;
    struct No* prox;
};

struct No* topo = NULL;

void push(int dado) {
    struct No* novo = malloc(sizeof(struct No));
    novo->dado = dado;
    novo->prox = topo;
    topo = novo;
}

int pop(int* dado) {
    if (topo == NULL) return 0;
    struct No* t = topo;
    *dado = t->dado;
    topo = t->prox;
    free(t);
    return 1;
}

void exibir() {
    for (struct No* i = topo; i != NULL; i = i->prox)
        printf("%d ", i->dado);
    printf("\n");
}

int main() {
    int v;

    if (!pop(&v)) printf("Vazia\n");

    push(1);
    exibir();
    pop(&v);

    push(1);
    push(2);
    push(3);
    exibir();
    pop(&v);
    exibir();

    return 0;
}