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

int push(struct Pilha* p, struct Acao a) {
    struct No* novo = malloc(sizeof(struct No));
    if (novo == NULL) return 0;
    novo->acao = a;
    novo->prox = p->topo;
    p->topo = novo;
    p->tamanho++;
    return 1;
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

// move todos os nos de origem para destino (inverte a ordem)
int inverter(struct Pilha* p) {
    struct Pilha aux;
    struct Acao a;
    inicializar(&aux);
    while (pop(p, &a))
        if (!push(&aux, a)) return 0;
    *p = aux;
    return 1;
}

// salva do topo ate a base, so os dados
int salvar(struct Pilha* p, char* nome) {
    FILE* f = fopen(nome, "wb");
    if (f == NULL) return 0;
    for (struct No* i = p->topo; i != NULL; i = i->prox) {
        if (fwrite(&i->acao, sizeof(struct Acao), 1, f) != 1) {
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return 1;
}

// le na ordem salva (topo primeiro) e corrige a inversao do push
int carregar(struct Pilha* p, char* nome) {
    inicializar(p);
    FILE* f = fopen(nome, "rb");
    if (f == NULL) return 1; // arquivo nao existe: pilha vazia
    struct Acao a;
    while (fread(&a, sizeof(struct Acao), 1, f) == 1) {
        if (!push(p, a)) {
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return inverter(p); // push inverteu, inverter desfaz
}

int main() {
    struct Pilha p, q;
    struct Acao a;
    inicializar(&p);

    printf("Sem arquivo:\n");
    carregar(&q, "historico.bin");
    exibir(&q);

    struct Acao x = {1, "acao A"};
    struct Acao y = {2, "acao B"};
    struct Acao z = {3, "acao C"};
    push(&p, x);
    push(&p, y);
    push(&p, z);

    printf("\nOriginal:\n");
    exibir(&p);

    printf("\nInvertida:\n");
    inverter(&p);
    exibir(&p);
    inverter(&p);

    if (!salvar(&p, "historico.bin")) printf("Erro ao salvar\n");

    if (!carregar(&q, "historico.bin")) printf("Erro ao carregar\n");
    printf("\nCarregada (mesma ordem do original):\n");
    exibir(&q);

    return 0;
}