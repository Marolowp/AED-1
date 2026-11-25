#include "chamados.h"

#include <stdio.h>
#include <stdlib.h>

static Urgencia definir_urgencia(TipoChamado tipo, TipoInstalacao tipo_instalacao) {
    if (tipo == CHAMADO_FIO_CAIDO) return URGENCIA_RISCO_VIDA;
    if (tipo_instalacao == INST_SERVICO_ESSENCIAL)
        return URGENCIA_SERVICO_ESSENCIAL;
    return URGENCIA_DEMAIS_CASOS;
}

const char *chamado_nome_tipo(TipoChamado tipo) {
    switch (tipo) {
        case CHAMADO_FIO_CAIDO: return "Fio caido";
        case CHAMADO_POSTE_DANIFICADO: return "Poste danificado";
        case CHAMADO_TRANSFORMADOR_DEFEITO: return "Transformador com defeito";
        case CHAMADO_FALTA_ENERGIA: return "Falta de energia";
        default: return "Desconhecido";
    }
}

static const char *nome_urgencia(Urgencia urgencia) {
    switch (urgencia) {
        case URGENCIA_RISCO_VIDA: return "1 - Risco a vida";
        case URGENCIA_SERVICO_ESSENCIAL: return "2 - Servico essencial";
        case URGENCIA_DEMAIS_CASOS: return "3 - Demais casos";
        default: return "Desconhecida";
    }
}

void central_chamados_inicializar(CentralChamados *central) {
    int i;
    if (central == NULL) return;
    for (i = 0; i < 3; i++) {
        central->niveis[i].inicio = NULL;
        central->niveis[i].fim = NULL;
        central->niveis[i].quantidade = 0;
    }
}

static void enfileirar(FilaUrgencia *fila, Chamado *chamado) {
    chamado->anterior = fila->fim;
    chamado->proximo = NULL;
    if (fila->fim != NULL) fila->fim->proximo = chamado;
    else fila->inicio = chamado;
    fila->fim = chamado;
    fila->quantidade++;
}

ResultadoAbertura central_abrir_chamado(CentralChamados *central,
                                        NoInstalacao *instalacoes,
                                        unsigned long long uc,
                                        TipoChamado tipo) {
    Instalacao *instalacao;
    Chamado *chamado;
    Urgencia urgencia;
    if (central == NULL || tipo < CHAMADO_FIO_CAIDO ||
        tipo > CHAMADO_FALTA_ENERGIA)
        return ABERTURA_TIPO_INVALIDO;

    instalacao = abb_instalacoes_buscar(instalacoes, uc);
    if (instalacao == NULL) return ABERTURA_INSTALACAO_INEXISTENTE;
    if (instalacao->chamado_ativo != NULL) return ABERTURA_DUPLICADA;

    chamado = malloc(sizeof(*chamado));
    if (chamado == NULL) return ABERTURA_MEMORIA_INSUFICIENTE;

    urgencia = definir_urgencia(tipo, instalacao->tipo);
    chamado->uc = uc;
    chamado->tipo = tipo;
    chamado->urgencia = urgencia;
    chamado->equipe_responsavel[0] = '\0';
    chamado->status = CHAMADO_ABERTO;
    chamado->anterior = NULL;
    chamado->proximo = NULL;

    /* A fila e indexada de 1 a 3; o vetor correspondente vai de 0 a 2. */
    enfileirar(&central->niveis[(int)urgencia - 1], chamado);
    instalacao->chamado_ativo = chamado;
    instalacao->status = SEM_ENERGIA;
    return ABERTURA_OK;
}

Chamado *central_proximo_chamado(CentralChamados *central) {
    int i;
    if (central == NULL) return NULL;
    for (i = 0; i < 3; i++)
        if (central->niveis[i].inicio != NULL)
            return central->niveis[i].inicio;
    return NULL;
}

static void imprimir_chamado(const Chamado *chamado) {
    printf("UC: %llu | Tipo: %s | Urgencia: %s | Status: Aberto\n",
           chamado->uc, chamado_nome_tipo(chamado->tipo),
           nome_urgencia(chamado->urgencia));
}

void central_exibir_proximo(CentralChamados *central) {
    Chamado *chamado = central_proximo_chamado(central);
    if (chamado == NULL) puts("Nao ha chamados pendentes.");
    else imprimir_chamado(chamado);
}

void central_listar_pendentes(const CentralChamados *central) {
    int i;
    Chamado *atual;
    int encontrou = 0;
    if (central == NULL) return;
    for (i = 0; i < 3; i++) {
        atual = central->niveis[i].inicio;
        while (atual != NULL) {
            imprimir_chamado(atual);
            encontrou = 1;
            atual = atual->proximo;
        }
    }
    if (!encontrou) puts("Nao ha chamados pendentes.");
}

void central_chamados_liberar(CentralChamados *central,
                              NoInstalacao *instalacoes) {
    int i;
    if (central == NULL) return;
    for (i = 0; i < 3; i++) {
        FilaUrgencia *fila = &central->niveis[i];
        Chamado *atual = fila->inicio;
        while (atual != NULL) {
            Chamado *proximo = atual->proximo;
            Instalacao *instalacao = abb_instalacoes_buscar(instalacoes, atual->uc);
            if (instalacao != NULL && instalacao->chamado_ativo == atual) {
                instalacao->chamado_ativo = NULL;
                instalacao->status = COM_ENERGIA;
            }
            free(atual);
            atual = proximo;
        }
        fila->inicio = NULL;
        fila->fim = NULL;
        fila->quantidade = 0;
    }
}
