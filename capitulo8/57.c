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
};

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

int push(struct Pilha* p, struct Acao a) {
    struct No* novo = malloc(sizeof(struct No));
    if (novo == NULL) return 0;
    novo->acao = a;
    novo->prox = p->topo;
    p->topo = novo;
    return 1;
}

int pop(struct Pilha* p, struct Acao* a) {
    if (p->topo == NULL) return 0;
    struct No* t = p->topo;
    *a = t->acao;
    p->topo = t->prox;
    free(t);
    return 1;
}

void exibir(struct Pilha* p) {
    if (p->topo == NULL) printf("Historico vazio\n");
    for (struct No* i = p->topo; i != NULL; i = i->prox)
        printf("%d - %s\n", i->acao.id, i->acao.desc);
}

void liberar_pilha(struct Pilha* p) {
    struct Acao a;
    while (pop(p, &a));
}

int salvar_no(struct No* n, FILE* f) {
    if (n == NULL) return 1;
    if (!salvar_no(n->prox, f)) return 0;
    return fwrite(&n->acao, sizeof(struct Acao), 1, f) == 1;
}

int salvar_pilha(struct Pilha* p, char* nome) {
    FILE* f = fopen(nome, "wb");
    if (f == NULL) return 0;
    int ok = salvar_no(p->topo, f);
    fclose(f);
    return ok;
}

int carregar_pilha(struct Pilha* p, char* nome) {
    FILE* f = fopen(nome, "rb");
    if (f == NULL) return 1;
    liberar_pilha(p);
    struct Acao a;
    while (fread(&a, sizeof(struct Acao), 1, f) == 1)
        if (!push(p, a)) {
            fclose(f);
            return 0;
        }
    fclose(f);
    return 1;
}

int fila_vazia(struct Fila* f) {
    return f->inicio == NULL;
}

int enfileirar(struct Fila* f, struct Jogador j) {
    struct NoF* novo = malloc(sizeof(struct NoF));
    if (novo == NULL) return 0;
    novo->jogador = j;
    novo->prox = NULL;
    if (fila_vazia(f))
        f->inicio = novo;
    else
        f->fim->prox = novo;
    f->fim = novo;
    return 1;
}

int desenfileirar(struct Fila* f, struct Jogador* j) {
    if (fila_vazia(f)) return 0;
    struct NoF* t = f->inicio;
    *j = t->jogador;
    f->inicio = t->prox;
    if (f->inicio == NULL) f->fim = NULL;
    free(t);
    return 1;
}

int front(struct Fila* f, struct Jogador* j) {
    if (fila_vazia(f)) return 0;
    *j = f->inicio->jogador;
    return 1;
}

void exibir_fila(struct Fila* f) {
    if (fila_vazia(f)) printf("Fila vazia\n");
    for (struct NoF* i = f->inicio; i != NULL; i = i->prox)
        printf("%d - %s\n", i->jogador.id, i->jogador.nome);
}

void liberar_fila(struct Fila* f) {
    struct Jogador j;
    while (desenfileirar(f, &j));
}

int salvar_fila(struct Fila* f, char* nome) {
    FILE* arq = fopen(nome, "wb");
    if (arq == NULL) return 0;
    for (struct NoF* i = f->inicio; i != NULL; i = i->prox)
        if (fwrite(&i->jogador, sizeof(struct Jogador), 1, arq) != 1) {
            fclose(arq);
            return 0;
        }
    fclose(arq);
    return 1;
}

int carregar_fila(struct Fila* f, char* nome) {
    FILE* arq = fopen(nome, "rb");
    if (arq == NULL) return 1;
    liberar_fila(f);
    struct Jogador j;
    while (fread(&j, sizeof(struct Jogador), 1, arq) == 1)
        if (!enfileirar(f, j)) {
            fclose(arq);
            return 0;
        }
    fclose(arq);
    return 1;
}

int atender(struct Fila* f, struct Pilha* p) {
    struct Jogador j;
    struct Acao a;
    char resp;

    if (!front(f, &j)) {
        printf("Ninguem na fila\n");
        return 0;
    }
    printf("Proximo: %d - %s\n", j.id, j.nome);
    printf("Confirmar atendimento? (s/n): ");
    scanf(" %c", &resp);
    if (resp != 's') {
        printf("Atendimento cancelado\n");
        return 0;
    }
    desenfileirar(f, &j);
    a.id = j.id;
    snprintf(a.desc, sizeof(a.desc), "Atendeu %s", j.nome);
    return push(p, a);
}

int main() {
    struct Fila f = { NULL, NULL };
    struct Pilha p = { NULL };
    struct Jogador j;
    int op;

    do {
        printf("\n1 Cadastrar\n2 Ver proximo\n3 Atender\n4 Ver fila\n");
        printf("5 Auditar historico\n7 Salvar\n8 Carregar\n0 Sair\nOpcao: ");
        scanf("%d", &op);

        switch (op) {
            case 1:
                printf("Id: ");
                scanf("%d", &j.id);
                printf("Nome: ");
                scanf(" %49[^\n]", j.nome);
                if (!enfileirar(&f, j)) printf("Erro de memoria\n");
                break;
            case 2:
                if (front(&f, &j)) printf("Proximo: %d - %s\n", j.id, j.nome);
                else printf("Ninguem na fila\n");
                break;
            case 3:
                atender(&f, &p);
                break;
            case 4:
                exibir_fila(&f);
                break;
            case 5:
                exibir(&p);
                break;
            case 0:
            case 7:
                if (salvar_fila(&f, "fila.bin") && salvar_pilha(&p, "pilha.bin"))
                    printf("Salvo\n");
                else
                    printf("Erro ao salvar\n");
                break;
            case 8:
                if (carregar_fila(&f, "fila.bin") && carregar_pilha(&p, "pilha.bin"))
                    printf("Carregado\n");
                else
                    printf("Erro ao carregar\n");
                break;
            default:
                printf("Opcao invalida\n");
        }
    } while (op != 0);

    liberar_fila(&f);
    liberar_pilha(&p);
    return 0;
}