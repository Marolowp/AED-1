#include <stdio.h>
#include <stdlib.h>

typedef struct Arv{
    char info;
    int valor;
    struct Arv* esq;
    struct Arv* dir;
} Arv;

Arv *Inicializa();
Arv *ArvCria(char c,int n, Arv *sae, Arv *sad);
int Quantidade(Arv* a, int *counter);
int Soma(Arv* a, int *value);
int Maior(Arv* a, int *big);

int main(){
    Arv* a1 = ArvCria('a', 1, Inicializa(), Inicializa());
    Arv* a2 = ArvCria('b', 2, Inicializa(), a1);
    Arv* a3 = ArvCria('c', 3, Inicializa(), Inicializa());
    Arv* a4 = ArvCria('d', 4, Inicializa(), Inicializa());
    Arv* a5 = ArvCria('e', 5, a3, a4);
    Arv* a = ArvCria('f', 6, a2, a5);

    int counter = 0;
    printf("Quantidade elementos: %d\n", Quantidade(a, &counter));

    int value = 0;
    printf("Soma valores: %d\n", Soma(a, &value));

    int biggest = 0;
    printf("Maior elemento: %d\n", Maior(a, &biggest));
}

Arv *Inicializa(){
    return NULL;
}

Arv *ArvCria(char c,int n, Arv *sae, Arv *sad){
    Arv *p = (Arv*)malloc(sizeof(Arv));

    if (p == NULL){
        return 0;
    }

    p->info = c;
    p->valor = n;
    p->esq = sae;
    p->dir = sad;
    return p;
}

int Quantidade(Arv *a, int *counter){
    if(a == NULL){
        return *counter;
    }
    (*counter)++;
    Quantidade(a->esq, counter);
    Quantidade(a->dir, counter);
    return *counter;
}

int Soma(Arv *a, int *value){
    if (a == NULL){
        return *value;
    }
    (*value)+= a->valor;
    Soma(a->esq, value);
    Soma(a->dir, value);
    return *value;
}

int Maior(Arv* a, int *big){
    if(a == NULL){
        return *big;
    }
    if ((*big) < a->valor){
        (*big) = a->valor;
    }
    Maior(a->esq, big);
    Maior(a->dir, big);
    return *big;
}