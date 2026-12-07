/*
 * tabela.h - Pilha de tabelas de simbolos do compilador G-V2.
 *
 * Cada escopo do programa (global, corpo de funcao, bloco com declaracoes)
 * tem a sua tabela de simbolos. As tabelas ficam em uma pilha: a do topo e
 * a do escopo mais interno e a da base e a do escopo global. Um nome e
 * procurado do topo para a base, e por isso uma variavel local esconde
 * outra de mesmo nome declarada em um escopo mais externo.
 *
 * Classe: diz se a entrada e uma variavel, um parametro ou uma funcao.
 *
 * Parametro: elemento da lista de parametros formais guardada dentro da
 * entrada de uma funcao. E a estrutura especial pedida no enunciado: os
 * nomes dos parametros so sao visiveis dentro da funcao (ficam na tabela
 * do corpo, que e removida ao final), mas o compilador precisa dos tipos
 * deles para conferir qualquer chamada. Como a lista pertence a entrada da
 * funcao, que fica no escopo global, ela continua disponivel depois que o
 * escopo do corpo e removido.
 *
 * Simbolo: uma entrada de tabela.
 *   nome              - lexema do identificador
 *   classe            - variavel, parametro ou funcao
 *   tipo              - tipo da variavel ou do parametro, ou tipo de
 *                       retorno da funcao
 *   posicao           - posicao na lista de declaracoes ou de parametros,
 *                       a partir de 1
 *   numeroParametros  - quantidade de parametros (funcao)
 *   parametros        - lista de parametros formais (funcao)
 *   global            - 1 se o simbolo esta no escopo da base da pilha
 *   deslocamento      - posicao na memoria em relacao ao registrador $fp,
 *                       preenchida pelo gerador de codigo
 *   proximo           - proximo simbolo da mesma tabela
 *
 * Escopo: uma tabela de simbolos (lista ligada) e o ponteiro para a tabela
 * que esta abaixo dela na pilha.
 *
 * Operacoes pedidas no enunciado:
 *   a) iniciaPilha       cria a pilha vazia
 *   b) empilhaEscopo     cria uma tabela nova e a coloca no topo
 *   c) pesquisaNome      procura um nome do topo para a base e devolve a
 *                        entrada encontrada ou NULL
 *   d) removeEscopo      elimina a tabela do topo
 *   e) insereFuncao      insere um nome de funcao com numero de parametros
 *                        e tipo de retorno; adicionaParametroFuncao
 *                        acrescenta um parametro a lista da funcao
 *   f) insereVariavel    insere um nome de variavel com tipo e posicao
 *   g) insereParametro   insere um nome de parametro com tipo e posicao
 *   h) eliminaPilha      remove todas as tabelas
 *
 * pesquisaEscopoAtual procura um nome apenas na tabela do topo e serve
 * para detectar nomes declarados duas vezes no mesmo escopo.
 */
#ifndef TABELA_H
#define TABELA_H

#include "ast.h"

typedef enum {
    CLASSE_VARIAVEL,
    CLASSE_PARAMETRO,
    CLASSE_FUNCAO
} Classe;

typedef struct Parametro {
    char *nome;
    Tipo tipo;
    int posicao;
    struct Parametro *proximo;
} Parametro;

typedef struct Simbolo {
    char *nome;
    Classe classe;
    Tipo tipo;
    int posicao;
    int numeroParametros;
    Parametro *parametros;
    int global;
    int deslocamento;
    struct Simbolo *proximo;
} Simbolo;

typedef struct Escopo {
    Simbolo *simbolos;
    struct Escopo *abaixo;
} Escopo;

void iniciaPilha(void);
void empilhaEscopo(void);
Simbolo *pesquisaNome(const char *nome);
Simbolo *pesquisaEscopoAtual(const char *nome);
void removeEscopo(void);
Simbolo *insereFuncao(const char *nome, int numeroParametros, Tipo tipoRetorno);
void adicionaParametroFuncao(Simbolo *funcao, const char *nome, Tipo tipo, int posicao);
Simbolo *insereVariavel(const char *nome, Tipo tipo, int posicao);
Simbolo *insereParametro(const char *nome, Tipo tipo, int posicao);
void eliminaPilha(void);

#endif
