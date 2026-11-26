
#include <stdio.h>
#include <stdlib.h>
#include "pilhafila.h"

int main() {

    Pilha pilha;
    Elem elem;
    Elem removido;

    // Inicializar pilha
    reset(&pilha);

    printf("Pilha criada!\n");

    // Verificar se está vazia
    printf("Pilha vazia? %s\n",
           empty(&pilha) ? "Sim" : "Nao");

    // Inserir elementos
    elem.a = 'A';
    push(&pilha, elem);

    elem.a = 'B';
    push(&pilha, elem);

    elem.a = 'C';
    push(&pilha, elem);

    elem.a = 'D';
    push(&pilha, elem);

    // Imprimir pilha
    printf("\nElementos da pilha:\n");
    print(&pilha);

    // Consultar topo
    printf("\nElemento do topo:\n");
    top(&pilha);

    // Consultar quantidade
    printf("\nQuantidade: %d\n", size(&pilha));

    // Remover elemento
    removido = pop(&pilha);
    printf("\nElemento removido: %c\n", removido.a);

    // Imprimir novamente
    printf("\nPilha apos pop:\n");
    print(&pilha);

    // Consultar novo topo
    printf("\nNovo topo:\n");
    top(&pilha);

    // Verificar quantidade
    printf("\nQuantidade: %d\n", size(&pilha));

    // Limpar pilha
    clear(&pilha);

    printf("\nPilha apos clear:\n");
    print(&pilha);

    printf("Pilha vazia? %s\n",
           empty(&pilha) ? "Sim" : "Nao");

    printf("Quantidade: %d\n", size(&pilha));

    return 0;
}
