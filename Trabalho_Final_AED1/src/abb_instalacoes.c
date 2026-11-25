#include "abb_instalacoes.h"

#include <stdio.h>
#include <stdlib.h>

static NoInstalacao *novo_no(Instalacao *instalacao) {
    NoInstalacao *no = malloc(sizeof(*no));
    if (no == NULL) return NULL;
    no->dado = instalacao;
    no->esquerda = NULL;
    no->direita = NULL;
    return no;
}

static int inserir_rec(NoInstalacao **raiz, Instalacao *instalacao) {
    if (*raiz == NULL) {
        *raiz = novo_no(instalacao);
        return *raiz != NULL;
    }
    if (instalacao->uc == (*raiz)->dado->uc) return 0;
    if (instalacao->uc < (*raiz)->dado->uc)
        return inserir_rec(&(*raiz)->esquerda, instalacao);
    return inserir_rec(&(*raiz)->direita, instalacao);
}

int abb_instalacoes_inserir(NoInstalacao **raiz, Instalacao *instalacao) {
    if (raiz == NULL || instalacao == NULL) return 0;
    return inserir_rec(raiz, instalacao);
}

Instalacao *abb_instalacoes_buscar(NoInstalacao *raiz, unsigned long long uc) {
    while (raiz != NULL) {
        if (uc == raiz->dado->uc) return raiz->dado;
        raiz = uc < raiz->dado->uc ? raiz->esquerda : raiz->direita;
    }
    return NULL;
}

static NoInstalacao *extrair_menor(NoInstalacao **raiz) {
    NoInstalacao *menor;
    if ((*raiz)->esquerda == NULL) {
        menor = *raiz;
        *raiz = menor->direita;
        menor->direita = NULL;
        return menor;
    }
    return extrair_menor(&(*raiz)->esquerda);
}

static int remover_rec(NoInstalacao **raiz, unsigned long long uc) {
    NoInstalacao *alvo, *sucessor;
    if (*raiz == NULL) return 0;
    if (uc < (*raiz)->dado->uc) return remover_rec(&(*raiz)->esquerda, uc);
    if (uc > (*raiz)->dado->uc) return remover_rec(&(*raiz)->direita, uc);

    alvo = *raiz;
    if (alvo->dado->chamado_ativo != NULL) return -1;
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

int abb_instalacoes_remover(NoInstalacao **raiz, unsigned long long uc) {
    if (raiz == NULL) return 0;
    return remover_rec(raiz, uc);
}

static const char *nome_tipo(TipoInstalacao tipo) {
    switch (tipo) {
        case INST_RESIDENCIAL: return "Residencial";
        case INST_COMERCIAL: return "Comercial";
        case INST_INDUSTRIAL: return "Industrial";
        case INST_SERVICO_ESSENCIAL: return "Servico essencial";
        default: return "Desconhecido";
    }
}

static void imprimir(const Instalacao *i) {
    printf("UC: %llu | Titular: %s | Tipo: %s | Status: %s\n",
           i->uc, i->titular, nome_tipo(i->tipo),
           i->status == SEM_ENERGIA ? "Sem energia" : "Com energia");
}

void abb_instalacoes_listar(NoInstalacao *raiz) {
    if (raiz == NULL) return;
    abb_instalacoes_listar(raiz->esquerda);
    imprimir(raiz->dado);
    abb_instalacoes_listar(raiz->direita);
}

void abb_instalacoes_listar_tipo(NoInstalacao *raiz, TipoInstalacao tipo) {
    if (raiz == NULL) return;
    abb_instalacoes_listar_tipo(raiz->esquerda, tipo);
    if (raiz->dado->tipo == tipo) imprimir(raiz->dado);
    abb_instalacoes_listar_tipo(raiz->direita, tipo);
}

void abb_instalacoes_listar_status(NoInstalacao *raiz, StatusInstalacao status) {
    if (raiz == NULL) return;
    abb_instalacoes_listar_status(raiz->esquerda, status);
    if (raiz->dado->status == status) imprimir(raiz->dado);
    abb_instalacoes_listar_status(raiz->direita, status);
}

size_t abb_instalacoes_contar_status(NoInstalacao *raiz, StatusInstalacao status) {
    if (raiz == NULL) return 0;
    return (raiz->dado->status == status ? 1U : 0U)
         + abb_instalacoes_contar_status(raiz->esquerda, status)
         + abb_instalacoes_contar_status(raiz->direita, status);
}

void abb_instalacoes_liberar(NoInstalacao **raiz) {
    if (raiz == NULL || *raiz == NULL) return;
    abb_instalacoes_liberar(&(*raiz)->esquerda);
    abb_instalacoes_liberar(&(*raiz)->direita);
    free((*raiz)->dado);
    free(*raiz);
    *raiz = NULL;
}
