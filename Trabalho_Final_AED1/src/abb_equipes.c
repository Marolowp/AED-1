#include "abb_equipes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static NoEquipe *novo_no(Equipe *equipe) {
    NoEquipe *no = malloc(sizeof(*no));
    if (no == NULL) return NULL;
    no->dado = equipe;
    no->esquerda = NULL;
    no->direita = NULL;
    return no;
}

static int inserir_rec(NoEquipe **raiz, Equipe *equipe) {
    int cmp;
    if (*raiz == NULL) {
        *raiz = novo_no(equipe);
        return *raiz != NULL;
    }
    cmp = strcmp(equipe->nome, (*raiz)->dado->nome);
    if (cmp == 0) return 0;
    if (cmp < 0) return inserir_rec(&(*raiz)->esquerda, equipe);
    return inserir_rec(&(*raiz)->direita, equipe);
}

int abb_equipes_inserir(NoEquipe **raiz, Equipe *equipe) {
    if (raiz == NULL || equipe == NULL) return 0;
    return inserir_rec(raiz, equipe);
}

Equipe *abb_equipes_buscar(NoEquipe *raiz, const char *nome) {
    int cmp;
    while (raiz != NULL) {
        cmp = strcmp(nome, raiz->dado->nome);
        if (cmp == 0) return raiz->dado;
        raiz = cmp < 0 ? raiz->esquerda : raiz->direita;
    }
    return NULL;
}

static NoEquipe *extrair_menor(NoEquipe **raiz) {
    NoEquipe *menor;
    if ((*raiz)->esquerda == NULL) {
        menor = *raiz;
        *raiz = menor->direita;
        menor->direita = NULL;
        return menor;
    }
    return extrair_menor(&(*raiz)->esquerda);
}

static int remover_rec(NoEquipe **raiz, const char *nome) {
    int cmp;
    NoEquipe *alvo, *sucessor;
    if (*raiz == NULL) return 0;
    cmp = strcmp(nome, (*raiz)->dado->nome);
    if (cmp < 0) return remover_rec(&(*raiz)->esquerda, nome);
    if (cmp > 0) return remover_rec(&(*raiz)->direita, nome);

    alvo = *raiz;
    if (alvo->dado->chamado_em_atendimento != NULL) return -1;
    if (alvo->esquerda == NULL) *raiz = alvo->direita;
    else if (alvo->direita == NULL) *raiz = alvo->esquerda;
    else {
        sucessor = extrair_menor(&alvo->direita);
        sucessor->esquerda = alvo->esquerda;
        sucessor->direita = alvo->direita;
        *raiz = sucessor;
    }
    free(alvo->dado);
    free(alvo);
    return 1;
}

int abb_equipes_remover(NoEquipe **raiz, const char *nome) {
    if (raiz == NULL || nome == NULL) return 0;
    return remover_rec(raiz, nome);
}

static void imprimir(const Equipe *e) {
    printf("Equipe: %s | Tipo: %s | Status: %s\n", e->nome,
           e->tipo == EQUIPE_LINHA_VIVA ? "Linha viva" : "Rede",
           e->status == EQUIPE_DISPONIVEL ? "Disponivel" : "Em atendimento");
}

void abb_equipes_listar(NoEquipe *raiz) {
    if (raiz == NULL) return;
    abb_equipes_listar(raiz->esquerda);
    imprimir(raiz->dado);
    abb_equipes_listar(raiz->direita);
}

void abb_equipes_liberar(NoEquipe **raiz) {
    if (raiz == NULL || *raiz == NULL) return;
    abb_equipes_liberar(&(*raiz)->esquerda);
    abb_equipes_liberar(&(*raiz)->direita);
    free((*raiz)->dado);
    free(*raiz);
    *raiz = NULL;
}
