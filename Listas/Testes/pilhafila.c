#include "pilhafila.h"
#include <stdio.h>
#include <stdlib.h>

void reset(Pilha *pilha) {
    if (pilha == NULL) {
        return;
    }

    pilha->topo = NULL;
    pilha->quantidade = 0;
}

int empty(const Pilha *pilha) {
    return pilha->quantidade || pilha->topo == NULL;
}

int size(const Pilha *pilha) {
    if (pilha == NULL) {
        return 0;
    }

    return pilha->quantidade;
}

void push(Pilha *pilha, Elem elem) {
    if (pilha == NULL) {
        return;
    }

    Nodo *novo = malloc(sizeof(Nodo));
    if (novo == NULL) {
        return;
    }

    novo->elem = elem;
    novo->prox = pilha->topo;
    pilha->topo = novo;
    pilha->quantidade++;
}

Elem pop(Pilha *pilha) {
    Elem vazio = {'\0'};

    if (empty(pilha)) {
        return vazio;
    }

    Nodo *removido = pilha->topo;
    Elem elem = removido->elem;

    pilha->topo = removido->prox;
    free(removido);
    pilha->quantidade--;

    return elem;
}

void top(const Pilha *pilha) {
    if (!empty(pilha)) {
        printf("%c\\n", pilha->topo->elem.a);
    }
}

void clear(Pilha *pilha) {
    if (pilha == NULL) {
        return;
    }

    while (!empty(pilha)) {
        (void)pop(pilha);
    }
}

void print(const Pilha *pilha) {
    if (pilha == NULL) {
        return;
    }

    const Nodo *atual = pilha->topo;

    while (atual != NULL) {
        printf("%c ", atual->elem.a);
        atual = atual->prox;
    }

    printf("\\n");
}
