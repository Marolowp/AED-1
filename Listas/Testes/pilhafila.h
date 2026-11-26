#ifndef PILHAFILA_H
#define PILHAFILA_H

typedef struct {
    char a;
} Elem;

typedef struct Nodo {
    Elem elem;
    struct Nodo *prox;
} Nodo;

typedef struct {
    Nodo *topo;
    int quantidade;
} Pilha;

void reset(Pilha *pilha);
int empty(const Pilha *pilha);
int size(const Pilha *pilha);
void push(Pilha *pilha, Elem elem);
Elem pop(Pilha *pilha);
void top(const Pilha *pilha);
void clear(Pilha *pilha);
void print(const Pilha *pilha);

#endif
