/*
 * tabela.c - Implementacao da pilha de tabelas de simbolos do G-V2.
 *
 * topo aponta para a tabela do escopo mais interno. Cada tabela e uma
 * lista ligada de simbolos e conhece a tabela que esta abaixo dela.
 *
 * iniciaPilha deixa a pilha vazia, eliminando o que houver nela.
 *
 * empilhaEscopo cria uma tabela vazia e a coloca no topo.
 *
 * removeEscopo retira a tabela do topo e libera todos os seus simbolos,
 * incluindo a lista de parametros das entradas de funcao.
 *
 * eliminaPilha remove todas as tabelas, uma a uma.
 *
 * insereSimbolo e a funcao interna que cria uma entrada na tabela do topo.
 * Ela marca o simbolo como global quando a tabela do topo e a da base da
 * pilha. insereVariavel, insereParametro e insereFuncao usam essa funcao e
 * preenchem a classe e os dados proprios de cada tipo de entrada.
 *
 * adicionaParametroFuncao acrescenta um parametro ao fim da lista de
 * parametros formais de uma funcao, preservando a ordem de declaracao.
 *
 * pesquisaEscopoAtual procura um nome so na tabela do topo.
 *
 * pesquisaNome procura um nome em todas as tabelas, do topo para a base, e
 * devolve a primeira entrada encontrada. Essa ordem de busca e o que
 * implementa a regra de que a declaracao mais interna prevalece.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabela.h"

static Escopo *topo = NULL;

static void liberaParametros(Parametro *parametro) {
    while (parametro != NULL) {
        Parametro *seguinte = parametro->proximo;
        free(parametro->nome);
        free(parametro);
        parametro = seguinte;
    }
}

void iniciaPilha(void) {
    eliminaPilha();
}

void empilhaEscopo(void) {
    Escopo *escopo = calloc(1, sizeof(Escopo));
    if (escopo == NULL) {
        printf("ERRO: memoria insuficiente\n");
        exit(1);
    }
    escopo->abaixo = topo;
    topo = escopo;
}

void removeEscopo(void) {
    Escopo *escopo = topo;
    Simbolo *simbolo;
    if (escopo == NULL) {
        return;
    }
    topo = escopo->abaixo;
    simbolo = escopo->simbolos;
    while (simbolo != NULL) {
        Simbolo *seguinte = simbolo->proximo;
        liberaParametros(simbolo->parametros);
        free(simbolo->nome);
        free(simbolo);
        simbolo = seguinte;
    }
    free(escopo);
}

void eliminaPilha(void) {
    while (topo != NULL) {
        removeEscopo();
    }
}

static Simbolo *insereSimbolo(const char *nome, Classe classe, Tipo tipo, int posicao) {
    Simbolo *simbolo = calloc(1, sizeof(Simbolo));
    if (simbolo == NULL) {
        printf("ERRO: memoria insuficiente\n");
        exit(1);
    }
    simbolo->nome = strdup(nome);
    simbolo->classe = classe;
    simbolo->tipo = tipo;
    simbolo->posicao = posicao;
    simbolo->global = topo->abaixo == NULL;
    simbolo->proximo = topo->simbolos;
    topo->simbolos = simbolo;
    return simbolo;
}

Simbolo *insereFuncao(const char *nome, int numeroParametros, Tipo tipoRetorno) {
    Simbolo *simbolo = insereSimbolo(nome, CLASSE_FUNCAO, tipoRetorno, 0);
    simbolo->numeroParametros = numeroParametros;
    return simbolo;
}

void adicionaParametroFuncao(Simbolo *funcao, const char *nome, Tipo tipo, int posicao) {
    Parametro *parametro = calloc(1, sizeof(Parametro));
    Parametro *ultimo = funcao->parametros;
    if (parametro == NULL) {
        printf("ERRO: memoria insuficiente\n");
        exit(1);
    }
    parametro->nome = strdup(nome);
    parametro->tipo = tipo;
    parametro->posicao = posicao;
    if (ultimo == NULL) {
        funcao->parametros = parametro;
        return;
    }
    while (ultimo->proximo != NULL) {
        ultimo = ultimo->proximo;
    }
    ultimo->proximo = parametro;
}

Simbolo *insereVariavel(const char *nome, Tipo tipo, int posicao) {
    return insereSimbolo(nome, CLASSE_VARIAVEL, tipo, posicao);
}

Simbolo *insereParametro(const char *nome, Tipo tipo, int posicao) {
    return insereSimbolo(nome, CLASSE_PARAMETRO, tipo, posicao);
}

Simbolo *pesquisaEscopoAtual(const char *nome) {
    Simbolo *simbolo;
    if (topo == NULL) {
        return NULL;
    }
    for (simbolo = topo->simbolos; simbolo != NULL; simbolo = simbolo->proximo) {
        if (strcmp(simbolo->nome, nome) == 0) {
            return simbolo;
        }
    }
    return NULL;
}

Simbolo *pesquisaNome(const char *nome) {
    Escopo *escopo;
    Simbolo *simbolo;
    for (escopo = topo; escopo != NULL; escopo = escopo->abaixo) {
        for (simbolo = escopo->simbolos; simbolo != NULL; simbolo = simbolo->proximo) {
            if (strcmp(simbolo->nome, nome) == 0) {
                return simbolo;
            }
        }
    }
    return NULL;
}
