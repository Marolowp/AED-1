#ifndef ABB_EQUIPES_H
#define ABB_EQUIPES_H

#include "modelos.h"

typedef struct NoEquipe {
    Equipe *dado;
    struct NoEquipe *esquerda;
    struct NoEquipe *direita;
} NoEquipe;

int abb_equipes_inserir(NoEquipe **raiz, Equipe *equipe);
Equipe *abb_equipes_buscar(NoEquipe *raiz, const char *nome);
int abb_equipes_remover(NoEquipe **raiz, const char *nome);
void abb_equipes_listar(NoEquipe *raiz);
void abb_equipes_liberar(NoEquipe **raiz);

#endif
