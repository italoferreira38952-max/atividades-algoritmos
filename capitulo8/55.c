#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* PILHA */
struct Acao {
    int id;
    char desc[50];
};

struct No {
    struct Acao acao;
    struct No* prox;
};

struct Pilha {
    struct No* topo;
    int tamanho;
};

/* ... funções da pilha continuam aqui ... */

/* FILA */
struct Jogador {
    int id;
    char nome[50];
};

struct NoF {
    struct Jogador jogador;
    struct NoF* prox;
};

struct Fila {
    struct NoF* inicio;
    struct NoF* fim;
};

void inicializar_fila(struct Fila* f) {
    f->inicio = NULL;
    f->fim = NULL;
}

int enfileirar(struct Fila* f, struct Jogador j) {
    struct NoF* novo = malloc(sizeof(struct NoF));
    if (novo == NULL) return 0;
    novo->jogador = j;
    novo->prox = NULL;
    if (f->inicio == NULL)
        f->inicio = novo;
    else
        f->fim->prox = novo;
    f->fim = novo;
    return 1;
}

int desenfileirar(struct Fila* f, struct Jogador* j) {
    if (f->inicio == NULL) return 0;
    struct NoF* t = f->inicio;
    *j = t->jogador;
    f->inicio = t->prox;
    if (f->inicio == NULL)
        f->fim = NULL;
    free(t);
    return 1;
}

void exibir_fila(struct Fila* f) {
    if (f->inicio == NULL) {
        printf("Fila vazia\n");
        return;
    }
    for (struct NoF* i = f->inicio; i != NULL; i = i->prox)
        printf("%d - %s\n", i->jogador.id, i->jogador.nome);
}

int main() {
    struct Fila f;
    struct Jogador j;
    inicializar_fila(&f);

    printf("Fila vazia:\n");
    exibir_fila(&f);
    if (!desenfileirar(&f, &j)) printf("Nada para remover\n");

    printf("\nUm elemento:\n");
    struct Jogador a = {1, "Jogador A"};
    enfileirar(&f, a);
    exibir_fila(&f);
    desenfileirar(&f, &j);
    printf("Removido: %d - %s\n", j.id, j.nome);
    exibir_fila(&f);

    printf("\nVarios elementos:\n");
    struct Jogador b = {2, "Jogador B"};
    struct Jogador c = {3, "Jogador C"};
    enfileirar(&f, a);
    enfileirar(&f, b);
    enfileirar(&f, c);
    exibir_fila(&f);
    desenfileirar(&f, &j);
    printf("Removido: %d - %s\n", j.id, j.nome);
    exibir_fila(&f);

    return 0;
}