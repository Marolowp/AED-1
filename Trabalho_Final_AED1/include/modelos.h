#ifndef MODELOS_H
#define MODELOS_H

#define TAM_NOME 100
#define TAM_TITULAR 120

typedef enum {
    INST_RESIDENCIAL = 1,
    INST_COMERCIAL,
    INST_INDUSTRIAL,
    INST_SERVICO_ESSENCIAL
} TipoInstalacao;

typedef enum {
    COM_ENERGIA = 1,
    SEM_ENERGIA
} StatusInstalacao;

typedef enum {
    EQUIPE_LINHA_VIVA = 1,
    EQUIPE_REDE
} TipoEquipe;

typedef enum {
    EQUIPE_DISPONIVEL = 1,
    EQUIPE_EM_ATENDIMENTO
} StatusEquipe;

typedef enum {
    CHAMADO_FIO_CAIDO = 1,
    CHAMADO_POSTE_DANIFICADO,
    CHAMADO_TRANSFORMADOR_DEFEITO,
    CHAMADO_FALTA_ENERGIA
} TipoChamado;

typedef enum {
    URGENCIA_RISCO_VIDA = 1,
    URGENCIA_SERVICO_ESSENCIAL,
    URGENCIA_DEMAIS_CASOS
} Urgencia;

typedef enum {
    CHAMADO_ABERTO = 1,
    CHAMADO_EM_ATENDIMENTO,
    CHAMADO_CONCLUIDO,
    CHAMADO_CANCELADO
} StatusChamado;

typedef struct Chamado Chamado;

/* O mesmo no sera movido entre fila, atendimento e historico. */
struct Chamado {
    unsigned long long uc;
    TipoChamado tipo;
    Urgencia urgencia;
    char equipe_responsavel[TAM_NOME];
    StatusChamado status;
    Chamado *anterior;
    Chamado *proximo;
};

typedef struct Instalacao {
    unsigned long long uc;
    char titular[TAM_TITULAR];
    TipoInstalacao tipo;
    StatusInstalacao status;
    Chamado *chamado_ativo;
} Instalacao;

typedef struct Equipe {
    char nome[TAM_NOME];
    TipoEquipe tipo;
    StatusEquipe status;
    Chamado *chamado_em_atendimento;
} Equipe;

#endif
