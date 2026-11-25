# Central de Despacho - AED I

Implementação incremental do Trabalho Final de Algoritmos e Estruturas de Dados I: cadastro de instalações e equipes por árvores binárias de busca (ABB), mais abertura e organização de chamados.

## Compilar e executar

Em um terminal com GCC e Make instalados, dentro desta pasta:

```sh
make
./central_despacho
```

No Windows, o executável gerado pode se chamar `central_despacho.exe`. Para remover o executável:

```sh
make clean
```

A compilação usa C11 e as opções `-Wall -Wextra -pedantic`.

## Abertura de chamados

- Localiza a instalação pela UC na ABB.
- Impede um segundo chamado ativo para a mesma instalação.
- Determina urgência: fio caído = 1; instalação de serviço essencial = 2; demais casos = 3.
- Insere o chamado no fim da fila duplamente encadeada daquele nível; assim, empates mantêm a ordem de chegada.
- Marca a instalação como sem energia e guarda nela um ponteiro para o chamado ativo.
- Permite consultar o próximo chamado e listar os pendentes em ordem de prioridade e chegada.

O encerramento e cancelamento ainda não estão implementados. Os chamados abertos ficam somente na memória durante a execução; ao sair, o programa libera os chamados pendentes e as estruturas do cadastro.

## O que esta etapa implementa

### Instalações

- Cadastro com UC única, titular, tipo e status inicial “com energia”.
- Busca por UC.
- Atualização do titular e do tipo. A UC não muda, pois é a chave de identificação.
- Remoção, exceto quando existir chamado ativo associado.
- Listagem em ordem crescente de UC, por tipo e por status.
- Contagem de instalações sem energia.

### Equipes

- Cadastro com nome único e tipo (Linha viva ou Rede).
- Busca pelo nome e listagem em ordem alfabética.
- Remoção, exceto quando a equipe estiver atendendo um chamado.

O estado inicial de uma equipe é “disponível”. O cadastro ainda não implementa filas de disponibilidade ou despacho.

## Estruturas escolhidas

- **ABB de instalações:** chave UC numérica. Busca, inserção e remoção têm custo O(h), em que h é a altura; para uma árvore equilibrada, O(log n), e no pior caso O(n).
- **ABB de equipes:** chave nome, comparada com `strcmp`, com as mesmas características de custo.
- **Três filas duplamente encadeadas:** uma para cada nível de urgência. Inserir no fim e consultar/remover do início são O(1); o mesmo nó `Chamado` mantém os elos anterior e próximo para ser reaproveitado em atendimento e histórico.
- Cada nó de árvore guarda um ponteiro para a entidade. A entidade é alocada separadamente uma única vez; a ABB não armazena uma cópia dela.
- A listagem em ordem usa percurso em ordem (esquerda, nó, direita).

As ABBs desta etapa não são auto-balanceadas. A ordem de inserção pode deixá-las inclinadas. Essa limitação deve ser considerada diante da exigência de muitas instalações; só adotaremos AVL se o grupo confirmar que esse conteúdo foi estudado e é permitido.

## Organização dos arquivos

- `include/modelos.h`: tipos enumerados e estruturas das entidades, incluindo `Chamado`.
- `include/abb_instalacoes.h`, `src/abb_instalacoes.c`: interface e implementação da ABB de instalações.
- `include/abb_equipes.h`, `src/abb_equipes.c`: interface e implementação da ABB de equipes.
- `include/chamados.h`, `src/chamados.c`: filas de urgência, abertura, consulta do próximo e listagem dos pendentes.
- `src/main.c`: menus de cadastro e chamados, além da entrada de dados.
- `Makefile`: compilação e limpeza.
- `docs/funcionamento.txt`: explicação didática do código desta etapa.

## Decisões e próximos módulos

O ponteiro para chamado ativo na instalação e o ponteiro para chamado em atendimento na equipe são inicializados como `NULL`, para integrar os módulos seguintes sem duplicar entidades. A remoção dessas entidades já verifica esses ponteiros.

Ainda serão necessários: cancelamento de chamados; filas de equipes disponíveis por tipo; despacho e encerramento; histórico paginado; consultas estratégicas; gerador de dados fictícios; e análise de memória com Valgrind. A compatibilidade entre os tipos de chamado e equipe precisa ser definida e registrada pelo grupo, pois o enunciado não traz um mapeamento completo.

## Requisito de dados fictícios

Use somente nomes, instalações e endereços inventados pelo grupo. Não insira dados reais de clientes.
