#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void inicializar(struct Pilha* p) {
    p->topo = NULL;
    p->tamanho = 0;
}

int esta_vazia(struct Pilha* p) {
    return p->topo == NULL;
}

void push(struct Pilha* p, int id, char* desc) {
    struct No* novo = malloc(sizeof(struct No));
    novo->acao.id = id;
    strcpy(novo->acao.desc, desc);
    novo->prox = p->topo;
    p->topo = novo;
    p->tamanho++;
}

int pop(struct Pilha* p, struct Acao* a) {
    if (esta_vazia(p)) return 0;
    struct No* t = p->topo;
    *a = t->acao;
    p->topo = t->prox;
    free(t);
    p->tamanho--;
    return 1;
}

int peek(struct Pilha* p, struct Acao* a) {
    if (esta_vazia(p)) return 0;
    *a = p->topo->acao;
    return 1;
}

void exibir(struct Pilha* p) {
    if (esta_vazia(p)) {
        printf("Pilha vazia\n");
        return;
    }
    for (struct No* i = p->topo; i != NULL; i = i->prox)
        printf("%d - %s\n", i->acao.id, i->acao.desc);
}

int main() {
    struct Pilha p;
    struct Acao a;
    inicializar(&p);

    printf("Vazia: %d\n", esta_vazia(&p));
    if (!peek(&p, &a)) printf("Peek falhou: nada para desfazer\n");

    push(&p, 1, "Abrir chamado");
    push(&p, 2, "Consultar cliente");
    push(&p, 3, "Registrar solucao");

    printf("\nAntes do peek (tamanho %d):\n", p.tamanho);
    exibir(&p);

    if (peek(&p, &a)) printf("\nPeek: %d - %s\n", a.id, a.desc);

    printf("\nDepois do peek (tamanho %d):\n", p.tamanho);
    exibir(&p);

    pop(&p, &a);
    printf("\nPop: %d - %s\n", a.id, a.desc);
    exibir(&p);

    return 0;
}