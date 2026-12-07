/*
 * ast.c - Construcao e impressao da arvore sintatica abstrata do G-V2.
 *
 * raiz guarda o no NO_PROGRAMA criado pelo analisador sintatico.
 *
 * criaNo aloca um no zerado e guarda nele a linha e o lexema. O lexema e
 * a copia feita pelo analisador lexico, e o no passa a ser o dono dela.
 * criaBinario cria um no de operador com dois operandos e usa a linha do
 * operando esquerdo.
 *
 * Declaracoes: na gramatica o tipo aparece depois da lista de nomes
 * ("a, v[10] : int;"). Por isso criaDeclaracao cria o no ainda sem o tipo
 * final, marcando apenas se o nome foi declarado como vetor (tipo
 * provisorio TIPO_VETOR_INT) e guardando o tamanho em valor. Quando o tipo
 * e reduzido, aplicaTipoDeclaracoes percorre a lista, troca o tipo
 * provisorio pelo tipo definitivo (int, car, vetor de int ou vetor de car)
 * e liga o ultimo no da lista as declaracoes seguintes.
 *
 * criaParametro e criaFuncao criam os nos de parametro e de funcao e ja os
 * encadeiam com o resto da lista. anexaNoFim e usado na lista de
 * argumentos, que na gramatica e recursiva a esquerda: cada novo argumento
 * entra no fim para manter a ordem em que foi escrito.
 *
 * valorCaractere recebe o lexema de uma constante caractere, com os
 * apostrofos, e devolve o codigo do caractere, tratando as sequencias de
 * escape.
 *
 * ehVetor diz se um tipo e vetor, tipoBase devolve o tipo dos elementos de
 * um vetor (ou o proprio tipo, se nao for vetor), tipoVetorDe devolve o
 * tipo vetor correspondente a um tipo basico e nomeTipo devolve o nome do
 * tipo para mensagens.
 *
 * imprimeArvore percorre a arvore em profundidade e escreve um no por
 * linha, com recuo proporcional ao nivel. A tabela nomes segue a mesma
 * ordem do enum Especie definido em ast.h.
 *
 * liberaArvore percorre a arvore liberando cada no e o seu lexema.
 */
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

No *raiz = NULL;

static const char *nomes[] = {
    "PROGRAMA",
    "FUNCAO",
    "PARAMETRO",
    "BLOCO",
    "DECLARACAO",
    "VAZIO",
    "COMANDO_EXPRESSAO",
    "RETORNE",
    "LEIA",
    "ESCREVA",
    "ESCREVA_CADEIA",
    "NOVALINHA",
    "SE",
    "ENQUANTO",
    "ATRIBUICAO",
    "OU",
    "E",
    "IGUAL",
    "DIFERENTE",
    "MENOR",
    "MAIOR",
    "MENORIGUAL",
    "MAIORIGUAL",
    "SOMA",
    "SUBTRACAO",
    "MULTIPLICACAO",
    "DIVISAO",
    "NEGATIVO",
    "NEGACAO",
    "IDENTIFICADOR",
    "INDICE",
    "CHAMADA",
    "INTEIRO",
    "CARACTERE"
};

No *criaNo(Especie especie, int linha, char *lexema) {
    No *no = calloc(1, sizeof(No));
    if (no == NULL) {
        printf("ERRO: memoria insuficiente\n");
        exit(1);
    }
    no->especie = especie;
    no->linha = linha;
    no->lexema = lexema;
    no->tipo = TIPO_NENHUM;
    return no;
}

No *criaBinario(Especie especie, No *esquerdo, No *direito) {
    No *no = criaNo(especie, esquerdo->linha, NULL);
    no->filho1 = esquerdo;
    no->filho2 = direito;
    return no;
}

No *criaDeclaracao(char *nome, int linha, int ehVetorDeclarado, int tamanho, No *resto) {
    No *no = criaNo(NO_DECLARACAO, linha, nome);
    no->tipo = ehVetorDeclarado ? TIPO_VETOR_INT : TIPO_NENHUM;
    no->valor = tamanho;
    no->proximo = resto;
    return no;
}

No *aplicaTipoDeclaracoes(No *lista, Tipo base, No *seguinte) {
    No *atual = lista;
    No *ultimo = lista;
    while (atual != NULL) {
        atual->tipo = atual->tipo == TIPO_VETOR_INT ? tipoVetorDe(base) : base;
        ultimo = atual;
        atual = atual->proximo;
    }
    ultimo->proximo = seguinte;
    return lista;
}

No *criaParametro(char *nome, int linha, Tipo tipo, No *resto) {
    No *no = criaNo(NO_PARAMETRO, linha, nome);
    no->tipo = tipo;
    no->proximo = resto;
    return no;
}

No *criaFuncao(char *nome, int linha, No *parametros, Tipo retorno, No *bloco, No *resto) {
    No *no = criaNo(NO_FUNCAO, linha, nome);
    no->tipo = retorno;
    no->filho1 = parametros;
    no->filho2 = bloco;
    no->proximo = resto;
    return no;
}

No *anexaNoFim(No *lista, No *novo) {
    No *atual = lista;
    if (lista == NULL) {
        return novo;
    }
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }
    atual->proximo = novo;
    return lista;
}

int valorCaractere(const char *lexema) {
    if (lexema[1] != '\\') {
        return (unsigned char) lexema[1];
    }
    switch (lexema[2]) {
        case 'n': return 10;
        case 't': return 9;
        case 'r': return 13;
        case '0': return 0;
        case 'a': return 7;
        case 'b': return 8;
        case 'f': return 12;
        case 'v': return 11;
        default: return (unsigned char) lexema[2];
    }
}

int ehVetor(Tipo tipo) {
    return tipo == TIPO_VETOR_INT || tipo == TIPO_VETOR_CAR;
}

Tipo tipoBase(Tipo tipo) {
    if (tipo == TIPO_VETOR_INT) {
        return TIPO_INT;
    }
    if (tipo == TIPO_VETOR_CAR) {
        return TIPO_CAR;
    }
    return tipo;
}

Tipo tipoVetorDe(Tipo base) {
    return base == TIPO_CAR ? TIPO_VETOR_CAR : TIPO_VETOR_INT;
}

const char *nomeTipo(Tipo tipo) {
    switch (tipo) {
        case TIPO_INT: return "int";
        case TIPO_CAR: return "car";
        case TIPO_VETOR_INT: return "vetor de int";
        case TIPO_VETOR_CAR: return "vetor de car";
        default: return "sem tipo";
    }
}

void imprimeArvore(No *no, int nivel) {
    while (no != NULL) {
        printf("%*s%s", nivel * 2, "", nomes[no->especie]);
        if (no->lexema != NULL) {
            printf(" %s", no->lexema);
        }
        if (no->especie == NO_INTEIRO || no->especie == NO_CARACTERE) {
            printf(" %d", no->valor);
        }
        if (no->especie == NO_DECLARACAO || no->especie == NO_PARAMETRO || no->especie == NO_FUNCAO) {
            printf(" : %s", nomeTipo(no->tipo));
        }
        if (no->especie == NO_DECLARACAO && ehVetor(no->tipo)) {
            printf(" [%d]", no->valor);
        }
        printf(" (linha %d)\n", no->linha);
        imprimeArvore(no->filho1, nivel + 1);
        imprimeArvore(no->filho2, nivel + 1);
        imprimeArvore(no->filho3, nivel + 1);
        no = no->proximo;
    }
}

void liberaArvore(No *no) {
    while (no != NULL) {
        No *seguinte = no->proximo;
        liberaArvore(no->filho1);
        liberaArvore(no->filho2);
        liberaArvore(no->filho3);
        free(no->lexema);
        free(no);
        no = seguinte;
    }
}
