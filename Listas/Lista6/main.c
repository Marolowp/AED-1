
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fila.h"

// Funcao auxiliar para preencher filas
void preencherFila(Fila *fila, float valores[], int quantidade) {
    Elem elemento;

    for (int i = 0; i < quantidade; i++) {
        elemento.valor = valores[i];
        enqueue(fila, elemento);
    }
}

int main() {

    Cliente cliente;
    Cliente atendido;

    // =========================================
    // EXERCICIO 2 - MAIOR ELEMENTO
    // =========================================

    printf("\n===== EXERCICIO 2 =====\n");

    Fila *fila2 = criarFila();

    float valores2[] = {10, 15, 20, 7, 30};

    preencherFila(fila2, valores2, 5);

    printf("Fila original:\n");
    print(fila2);

    printf("Maior elemento: %.2f\n", maior(fila2));

    printf("Fila apos busca:\n");
    print(fila2);

    clear(fila2);
    free(fila2);


    // =========================================
    // EXERCICIO 3 - INVERTER FILA
    // =========================================

    printf("\n===== EXERCICIO 3 =====\n");

    Fila *fila3 = criarFila();

    float valores3[] = {10, 20, 30, 40};

    preencherFila(fila3, valores3, 4);

    printf("Fila original:\n");
    print(fila3);

    inverterFila(fila3);

    printf("Fila invertida:\n");
    print(fila3);

    clear(fila3);
    free(fila3);


    // =========================================
    // EXERCICIO 4 - PARES E IMPARES
    // =========================================

    printf("\n===== EXERCICIO 4 =====\n");

    Fila *fila4 = criarFila();
    Fila *pares = criarFila();
    Fila *impares = criarFila();

    float valores4[] = {10, 15, 20, 7, 30};

    preencherFila(fila4, valores4, 5);

    printf("Fila original:\n");
    print(fila4);

    separarParesImpares(fila4, pares, impares);

    printf("Fila de pares:\n");
    print(pares);

    printf("Fila de impares:\n");
    print(impares);

    printf("Fila original preservada:\n");
    print(fila4);

    clear(fila4);
    clear(pares);
    clear(impares);

    free(fila4);
    free(pares);
    free(impares);


    // =========================================
    // EXERCICIO 5 - REMOVER VALOR
    // =========================================

    printf("\n===== EXERCICIO 5 =====\n");

    Fila *fila5 = criarFila();

    float valores5[] = {10, 20, 30, 20, 40};

    preencherFila(fila5, valores5, 5);

    printf("Fila original:\n");
    print(fila5);

    remover(fila5, 20);

    printf("Fila apos remover 20:\n");
    print(fila5);

    clear(fila5);
    free(fila5);


    // =========================================
    // EXERCICIO 6 - INTERCALAR FILAS
    // =========================================

    printf("\n===== EXERCICIO 6 =====\n");

    Fila *fila61 = criarFila();
    Fila *fila62 = criarFila();
    Fila *resultado = criarFila();

    float valores61[] = {10, 20, 30};
    float valores62[] = {40, 50, 60};

    preencherFila(fila61, valores61, 3);
    preencherFila(fila62, valores62, 3);

    printf("Fila 1:\n");
    print(fila61);

    printf("Fila 2:\n");
    print(fila62);

    // CORRIGIDO: agora recebe as tres filas
    intercalar(fila61, fila62, resultado);

    printf("Fila resultante:\n");
    print(resultado);

    clear(fila61);
    clear(fila62);
    clear(resultado);

    free(fila61);
    free(fila62);
    free(resultado);


    // =========================================
    // EXERCICIO 7 - SISTEMA DE SENHAS
    // =========================================

    printf("\n===== EXERCICIO 7 =====\n");

    Fila *fila7 = criarFila();

    printf("\n--- Gerando senhas ---\n");

    printf("Senha gerada: %d\n", gerarSenha(fila7));
    printf("Senha gerada: %d\n", gerarSenha(fila7));
    printf("Senha gerada: %d\n", gerarSenha(fila7));
    printf("Senha gerada: %d\n", gerarSenha(fila7));

    printf("\nSenhas aguardando:\n");
    print(fila7);

    printf("Quantidade: %d\n", size(fila7));

    printf("\nProxima senha: %d\n", consultarSenha(fila7));

    printf("\n--- Chamando senhas ---\n");

    printf("Senha chamada: %d\n", chamarSenha(fila7));
    printf("Senha chamada: %d\n", chamarSenha(fila7));

    printf("Proxima senha: %d\n", consultarSenha(fila7));

    printf("Quantidade: %d\n", size(fila7));

    printf("\nChamando restantes:\n");

    printf("Senha chamada: %d\n", chamarSenha(fila7));
    printf("Senha chamada: %d\n", chamarSenha(fila7));

    printf("Fila vazia? %s\n",
           empty(fila7) ? "Sim" : "Nao");

    clear(fila7);
    free(fila7);


    // =========================================
    // EXERCICIO 8 - ATENDIMENTO DA CLINICA
    // =========================================

    printf("\n===== EXERCICIO 8 =====\n");

    // CORRIGIDO: nome diferente de qualquer outra fila
    FilaCliente *filaClinica = criarFilaCliente();

    if (filaClinica == NULL) {
        printf("Erro ao criar fila de pacientes!\n");
        return 1;
    }

    printf("\n--- Cadastrando pacientes ---\n");

    cliente.numero = 101;
    strcpy(cliente.nome, "Ana Silva");
    enqueueCliente(filaClinica, cliente);

    cliente.numero = 102;
    strcpy(cliente.nome, "Joao Souza");
    enqueueCliente(filaClinica, cliente);

    cliente.numero = 103;
    strcpy(cliente.nome, "Maria Santos");
    enqueueCliente(filaClinica, cliente);

    cliente.numero = 104;
    strcpy(cliente.nome, "Pedro Costa");
    enqueueCliente(filaClinica, cliente);


    printf("\n--- Pacientes aguardando ---\n");
    printCliente(filaClinica);

    printf("\nQuantidade: %d\n",
           sizeCliente(filaClinica));

    printf("Fila vazia? %s\n",
           emptyCliente(filaClinica) ? "Sim" : "Nao");


    printf("\n--- Proximo paciente ---\n");
    frontCliente(filaClinica);


    printf("\n--- Chamando pacientes ---\n");

    atendido = dequeueCliente(filaClinica);

    printf("Atendido: %d - %s\n",
           atendido.numero, atendido.nome);

    atendido = dequeueCliente(filaClinica);

    printf("Atendido: %d - %s\n",
           atendido.numero, atendido.nome);


    printf("\n--- Proximo paciente ---\n");
    frontCliente(filaClinica);


    printf("\n--- Pacientes restantes ---\n");
    printCliente(filaClinica);

    printf("\nQuantidade: %d\n",
           sizeCliente(filaClinica));


    printf("\n--- Limpando fila ---\n");

    clearCliente(filaClinica);

    printf("Quantidade apos clear: %d\n",
           sizeCliente(filaClinica));

    printf("Fila vazia? %s\n",
           emptyCliente(filaClinica) ? "Sim" : "Nao");

    free(filaClinica);


    // =========================================
    // FINALIZACAO
    // =========================================

    printf("\n=================================\n");
    printf(" TODOS OS TESTES FINALIZADOS!\n");
    printf("=================================\n");

    return 0;
}
