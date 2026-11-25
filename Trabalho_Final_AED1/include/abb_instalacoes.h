#ifndef ABB_INSTALACOES_H
#define ABB_INSTALACOES_H

#include <stddef.h>
#include "modelos.h"

typedef struct NoInstalacao {
    Instalacao *dado;
    struct NoInstalacao *esquerda;
    struct NoInstalacao *direita;
} NoInstalacao;

int abb_instalacoes_inserir(NoInstalacao **raiz, Instalacao *instalacao);
Instalacao *abb_instalacoes_buscar(NoInstalacao *raiz, unsigned long long uc);
int abb_instalacoes_remover(NoInstalacao **raiz, unsigned long long uc);
void abb_instalacoes_listar(NoInstalacao *raiz);
void abb_instalacoes_listar_tipo(NoInstalacao *raiz, TipoInstalacao tipo);
void abb_instalacoes_listar_status(NoInstalacao *raiz, StatusInstalacao status);
size_t abb_instalacoes_contar_status(NoInstalacao *raiz, StatusInstalacao status);
void abb_instalacoes_liberar(NoInstalacao **raiz);

#endif
