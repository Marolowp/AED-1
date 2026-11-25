#include "abb_equipes.h"
#include "abb_instalacoes.h"
#include "chamados.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int entrada_finalizada = 0;

static void ler_texto(const char *mensagem, char *destino, size_t capacidade) {
    size_t tamanho;
    printf("%s", mensagem);
    if (fgets(destino, (int)capacidade, stdin) == NULL) {
        entrada_finalizada = 1;
        destino[0] = '\0';
        return;
    }
    tamanho = strlen(destino);
    if (tamanho > 0 && destino[tamanho - 1] == '\n') destino[--tamanho] = '\0';
    else {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {}
    }
    while (tamanho > 0 && isspace((unsigned char)destino[tamanho - 1]))
        destino[--tamanho] = '\0';
}

static int ler_opcao(const char *mensagem) {
    char linha[32];
    char *fim;
    long valor;
    ler_texto(mensagem, linha, sizeof(linha));
    valor = strtol(linha, &fim, 10);
    while (isspace((unsigned char)*fim)) fim++;
    if (linha[0] == '\0' || *fim != '\0') return -1;
    return (int)valor;
}

static int ler_uc(unsigned long long *uc) {
    char linha[64];
    char *fim;
    unsigned long long valor;
    ler_texto("UC: ", linha, sizeof(linha));
    if (linha[0] == '-' || linha[0] == '\0') return 0;
    valor = strtoull(linha, &fim, 10);
    while (isspace((unsigned char)*fim)) fim++;
    if (*fim != '\0') return 0;
    *uc = valor;
    return 1;
}

static TipoInstalacao ler_tipo_instalacao(void) {
    puts("Tipo: 1-Residencial  2-Comercial  3-Industrial  4-Servico essencial");
    return (TipoInstalacao)ler_opcao("Escolha: ");
}

static TipoChamado ler_tipo_chamado(void) {
    puts("Tipo: 1-Fio caido  2-Poste danificado");
    puts("      3-Transformador com defeito  4-Falta de energia");
    return (TipoChamado)ler_opcao("Escolha: ");
}

static void cadastrar_instalacao(NoInstalacao **raiz) {
    Instalacao *i;
    unsigned long long uc;
    if (!ler_uc(&uc)) { puts("UC invalida."); return; }
    if (abb_instalacoes_buscar(*raiz, uc) != NULL) {
        puts("Ja existe uma instalacao com essa UC."); return;
    }
    i = malloc(sizeof(*i));
    if (i == NULL) { puts("Memoria insuficiente."); return; }
    i->uc = uc;
    ler_texto("Nome do titular: ", i->titular, sizeof(i->titular));
    i->tipo = ler_tipo_instalacao();
    if (i->tipo < INST_RESIDENCIAL || i->tipo > INST_SERVICO_ESSENCIAL ||
        i->titular[0] == '\0') {
        puts("Dados invalidos; cadastro cancelado."); free(i); return;
    }
    i->status = COM_ENERGIA;
    i->chamado_ativo = NULL;
    if (!abb_instalacoes_inserir(raiz, i)) {
        puts("Nao foi possivel inserir (UC duplicada ou memoria insuficiente).");
        free(i); return;
    }
    puts("Instalacao cadastrada.");
}

static void consultar_instalacao(NoInstalacao *raiz) {
    unsigned long long uc;
    Instalacao *i;
    if (!ler_uc(&uc)) { puts("UC invalida."); return; }
    i = abb_instalacoes_buscar(raiz, uc);
    if (i == NULL) puts("Instalacao nao encontrada.");
    else {
        NoInstalacao temporario = {i, NULL, NULL};
        abb_instalacoes_listar(&temporario);
    }
}

static void atualizar_instalacao(NoInstalacao *raiz) {
    unsigned long long uc;
    Instalacao *i;
    char titular[TAM_TITULAR];
    TipoInstalacao tipo;
    if (!ler_uc(&uc)) { puts("UC invalida."); return; }
    i = abb_instalacoes_buscar(raiz, uc);
    if (i == NULL) { puts("Instalacao nao encontrada."); return; }
    ler_texto("Novo nome do titular (Enter mantem o atual): ", titular, sizeof(titular));
    if (titular[0] != '\0') strcpy(i->titular, titular);
    puts("Informe o novo tipo (0 mantem o atual).");
    tipo = (TipoInstalacao)ler_opcao("Tipo: ");
    if (tipo == 0) { puts("Dados atualizados."); return; }
    if (tipo < INST_RESIDENCIAL || tipo > INST_SERVICO_ESSENCIAL) {
        puts("Tipo invalido; titular, se informado, foi atualizado."); return;
    }
    i->tipo = tipo;
    puts("Dados atualizados.");
}

static void remover_instalacao(NoInstalacao **raiz) {
    unsigned long long uc;
    int resultado;
    if (!ler_uc(&uc)) { puts("UC invalida."); return; }
    resultado = abb_instalacoes_remover(raiz, uc);
    if (resultado == 1) puts("Instalacao removida.");
    else if (resultado == -1) puts("Nao e possivel remover: existe chamado ativo.");
    else puts("Instalacao nao encontrada.");
}

static void menu_instalacoes(NoInstalacao **raiz) {
    int opcao;
    do {
        puts("\n--- Cadastro de instalacoes ---");
        puts("1 Cadastrar  2 Consultar UC  3 Atualizar  4 Remover");
        puts("5 Listar todas  6 Listar por tipo  7 Listar sem energia");
        puts("8 Contar sem energia  0 Voltar");
        opcao = ler_opcao("Opcao: ");
        switch (opcao) {
            case 1: cadastrar_instalacao(raiz); break;
            case 2: consultar_instalacao(*raiz); break;
            case 3: atualizar_instalacao(*raiz); break;
            case 4: remover_instalacao(raiz); break;
            case 5: abb_instalacoes_listar(*raiz); break;
            case 6: {
                TipoInstalacao tipo = ler_tipo_instalacao();
                if (tipo >= INST_RESIDENCIAL && tipo <= INST_SERVICO_ESSENCIAL)
                    abb_instalacoes_listar_tipo(*raiz, tipo);
                else puts("Tipo invalido.");
                break;
            }
            case 7: abb_instalacoes_listar_status(*raiz, SEM_ENERGIA); break;
            case 8: printf("Instalacoes sem energia: %zu\n",
                           abb_instalacoes_contar_status(*raiz, SEM_ENERGIA)); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    } while (opcao != 0 && !entrada_finalizada);
}

static void cadastrar_equipe(NoEquipe **raiz) {
    Equipe *e = malloc(sizeof(*e));
    int tipo;
    if (e == NULL) { puts("Memoria insuficiente."); return; }
    ler_texto("Nome da equipe: ", e->nome, sizeof(e->nome));
    if (e->nome[0] == '\0') { puts("Nome vazio."); free(e); return; }
    if (abb_equipes_buscar(*raiz, e->nome) != NULL) {
        puts("Ja existe equipe com esse nome."); free(e); return;
    }
    puts("Tipo: 1-Linha viva  2-Rede");
    tipo = ler_opcao("Escolha: ");
    if (tipo != EQUIPE_LINHA_VIVA && tipo != EQUIPE_REDE) {
        puts("Tipo invalido."); free(e); return;
    }
    e->tipo = (TipoEquipe)tipo;
    e->status = EQUIPE_DISPONIVEL;
    e->chamado_em_atendimento = NULL;
    if (!abb_equipes_inserir(raiz, e)) {
        puts("Nao foi possivel inserir a equipe."); free(e); return;
    }
    puts("Equipe cadastrada.");
}

static void consultar_equipe(NoEquipe *raiz) {
    char nome[TAM_NOME];
    Equipe *e;
    ler_texto("Nome da equipe: ", nome, sizeof(nome));
    e = abb_equipes_buscar(raiz, nome);
    if (e == NULL) puts("Equipe nao encontrada.");
    else printf("Equipe: %s | Tipo: %s | Status: %s\n", e->nome,
                e->tipo == EQUIPE_LINHA_VIVA ? "Linha viva" : "Rede",
                e->status == EQUIPE_DISPONIVEL ? "Disponivel" : "Em atendimento");
}

static void remover_equipe(NoEquipe **raiz) {
    char nome[TAM_NOME];
    int resultado;
    ler_texto("Nome da equipe: ", nome, sizeof(nome));
    resultado = abb_equipes_remover(raiz, nome);
    if (resultado == 1) puts("Equipe removida.");
    else if (resultado == -1) puts("Nao e possivel remover equipe em atendimento.");
    else puts("Equipe nao encontrada.");
}

static void menu_equipes(NoEquipe **raiz) {
    int opcao;
    do {
        puts("\n--- Cadastro de equipes ---");
        puts("1 Cadastrar  2 Consultar nome  3 Listar  4 Remover  0 Voltar");
        opcao = ler_opcao("Opcao: ");
        switch (opcao) {
            case 1: cadastrar_equipe(raiz); break;
            case 2: consultar_equipe(*raiz); break;
            case 3: abb_equipes_listar(*raiz); break;
            case 4: remover_equipe(raiz); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    } while (opcao != 0 && !entrada_finalizada);
}

static void abrir_chamado(NoInstalacao *instalacoes, CentralChamados *central) {
    unsigned long long uc;
    TipoChamado tipo;
    ResultadoAbertura resultado;
    if (!ler_uc(&uc)) { puts("UC invalida."); return; }
    tipo = ler_tipo_chamado();
    resultado = central_abrir_chamado(central, instalacoes, uc, tipo);
    switch (resultado) {
        case ABERTURA_OK:
            puts("Chamado aberto. A instalacao foi marcada sem energia.");
            break;
        case ABERTURA_INSTALACAO_INEXISTENTE:
            puts("Nao existe instalacao cadastrada com essa UC.");
            break;
        case ABERTURA_DUPLICADA:
            puts("Ja existe chamado ativo para essa instalacao; nao foi criado outro.");
            break;
        case ABERTURA_MEMORIA_INSUFICIENTE:
            puts("Memoria insuficiente; o chamado nao foi aberto.");
            break;
        case ABERTURA_TIPO_INVALIDO:
        default:
            puts("Tipo de chamado invalido.");
            break;
    }
}

static void menu_chamados(NoInstalacao *instalacoes, CentralChamados *central) {
    int opcao;
    do {
        puts("\n--- Central de chamados ---");
        puts("1 Abrir chamado  2 Consultar proximo  3 Listar pendentes  0 Voltar");
        opcao = ler_opcao("Opcao: ");
        switch (opcao) {
            case 1: abrir_chamado(instalacoes, central); break;
            case 2: central_exibir_proximo(central); break;
            case 3: central_listar_pendentes(central); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    } while (opcao != 0 && !entrada_finalizada);
}

int main(void) {
    NoInstalacao *instalacoes = NULL;
    NoEquipe *equipes = NULL;
    CentralChamados chamados;
    int opcao;
    central_chamados_inicializar(&chamados);
    do {
        puts("\n=== Central de Despacho ===");
        puts("1 Instalacoes  2 Equipes  3 Chamados  0 Sair");
        opcao = ler_opcao("Opcao: ");
        switch (opcao) {
            case 1: menu_instalacoes(&instalacoes); break;
            case 2: menu_equipes(&equipes); break;
            case 3: menu_chamados(instalacoes, &chamados); break;
            case 0: break;
            default: puts("Opcao invalida.");
        }
    } while (opcao != 0 && !entrada_finalizada);
    central_chamados_liberar(&chamados, instalacoes);
    abb_instalacoes_liberar(&instalacoes);
    abb_equipes_liberar(&equipes);
    puts("Memoria do cadastro liberada. Ate logo.");
    return 0;
}
