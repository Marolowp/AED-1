#ifndef CHAMADOS_H
#define CHAMADOS_H

#include <stddef.h>
#include "abb_instalacoes.h"
#include "modelos.h"

typedef struct {
    Chamado *inicio;
    Chamado *fim;
    size_t quantidade;
} FilaUrgencia;

typedef struct {
    FilaUrgencia niveis[3];
} CentralChamados;

typedef enum {
    ABERTURA_OK = 1,
    ABERTURA_INSTALACAO_INEXISTENTE,
    ABERTURA_DUPLICADA,
    ABERTURA_MEMORIA_INSUFICIENTE,
    ABERTURA_TIPO_INVALIDO
} ResultadoAbertura;

void central_chamados_inicializar(CentralChamados *central);
ResultadoAbertura central_abrir_chamado(CentralChamados *central,
                                        NoInstalacao *instalacoes,
                                        unsigned long long uc,
                                        TipoChamado tipo);
Chamado *central_proximo_chamado(CentralChamados *central);
void central_exibir_proximo(CentralChamados *central);
void central_listar_pendentes(const CentralChamados *central);
void central_chamados_liberar(CentralChamados *central,
                              NoInstalacao *instalacoes);
const char *chamado_nome_tipo(TipoChamado tipo);

#endif
