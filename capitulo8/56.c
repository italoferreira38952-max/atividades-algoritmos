#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int fila_vazia(struct Fila* f) {
    return f->inicio == NULL;
}

int front(struct Fila* f, struct Jogador* j) {
    if (fila_vazia(f)) return 0;
    *j = f->inicio->jogador;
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
    struct Fila f;
    struct Pilha p;
    struct Jogador x = {1, "Jogador A"};
    struct Jogador y = {2, "Jogador B"};

    inicializar_fila(&f);
    inicializar(&p);

    atender(&f, &p);

    enfileirar(&f, x);
    enfileirar(&f, y);

    printf("\nFila:\n");
    exibir_fila(&f);

    atender(&f, &p);

    printf("\nFila agora:\n");
    exibir_fila(&f);
    printf("\nPilha agora:\n");
    exibir(&p);

    return 0;
}