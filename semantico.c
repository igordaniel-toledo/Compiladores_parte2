/*
 * semantico.c - Analisador semantico da linguagem G-V2.
 *
 * Faz um percurso na arvore sintatica abstrata, da raiz para as folhas e
 * da esquerda para a direita, usando a pilha de tabelas de simbolos
 * (tabela.h) para controlar os escopos. O primeiro erro encontrado e
 * impresso no formato "ERRO: mensagem na linha N" e encerra a compilacao.
 *
 * Ordem do percurso (analisaSemantica):
 *   1. Empilha o escopo global e insere as variaveis globais.
 *   2. Analisa cada funcao, na ordem em que foi declarada.
 *   3. Analisa o bloco do principal.
 *   4. Elimina a pilha de tabelas.
 *
 * Escopos:
 *   - As variaveis globais e os nomes das funcoes ficam na tabela da base
 *     da pilha. Uma funcao so pode ser chamada depois de declarada, porque
 *     so entra na tabela quando o percurso chega nela. Ela e inserida
 *     antes da analise do seu corpo, o que permite recursao.
 *   - Os parametros de uma funcao ficam na mesma tabela das variaveis do
 *     bloco mais externo da funcao. Por isso analisaFuncao empilha um
 *     escopo, insere os parametros e chama analisaBloco pedindo que o
 *     bloco reaproveite esse escopo. Declarar no bloco externo uma
 *     variavel com nome de parametro vira erro de nome repetido, e
 *     declarar em um bloco aninhado e permitido.
 *   - Um bloco comum so cria escopo novo se tiver declaracoes.
 *   - Os parametros tambem sao copiados para a lista guardada na entrada
 *     da funcao, que e o que permite conferir as chamadas depois que o
 *     escopo do corpo foi removido.
 *
 * funcaoAtual aponta para a entrada da funcao que esta sendo analisada e
 * vale NULL durante a analise do principal. E usada pelo comando retorne.
 *
 * Regras de declaracao (insereDeclaracoes, analisaFuncao):
 *   - um nome nao pode ser declarado duas vezes no mesmo escopo;
 *   - o tamanho de um vetor deve ser maior que zero;
 *   - uma funcao nao pode ter o nome de uma variavel global nem de outra
 *     funcao, e nao pode ter dois parametros com o mesmo nome.
 *
 * Regras de expressao (analisaExpressao, que devolve o tipo e o grava no
 * no):
 *   - constante inteira tem tipo int e constante caractere tem tipo car;
 *   - identificador deve estar declarado e nao pode ser nome de funcao;
 *   - em v[e], v deve ser vetor e e deve ser int; o tipo e o tipo basico
 *     do vetor;
 *   - em uma chamada, o nome deve ser de funcao, a quantidade de
 *     argumentos deve ser igual a de parametros e cada argumento deve ter
 *     exatamente o tipo do parametro da mesma posicao (um vetor so e
 *     aceito onde o parametro e vetor do mesmo tipo basico); o tipo da
 *     chamada e o tipo de retorno da funcao;
 *   - na atribuicao os dois lados devem ter o mesmo tipo; entre vetores
 *     isso significa o mesmo tipo basico, e o efeito e copiar o endereco;
 *   - operadores aritmeticos e o menos unario exigem operandos int e
 *     resultam em int;
 *   - operadores logicos (ou, e, negacao) exigem operandos int e resultam
 *     em int;
 *   - operadores relacionais exigem operandos de mesmo tipo basico e
 *     resultam em int.
 *
 * Regras de comando (analisaComando):
 *   - retorne so pode aparecer dentro de funcao e a expressao deve ter o
 *     tipo de retorno da funcao;
 *   - leia recebe uma variavel simples ou um elemento de vetor;
 *   - escreva recebe uma expressao de tipo basico;
 *   - a condicao de se e de enquanto deve ser de tipo basico (zero e
 *     falso, diferente de zero e verdadeiro).
 */
#include <stdio.h>
#include <stdlib.h>
#include "semantico.h"
#include "tabela.h"

static Simbolo *funcaoAtual = NULL;

static Tipo analisaExpressao(No *no);
static void analisaComando(No *no);
static void analisaBloco(No *bloco, int reaproveitaEscopo);

static void erroSemantico(int linha, const char *mensagem, const char *nome) {
    if (nome != NULL) {
        printf("ERRO: %s '%s' na linha %d\n", mensagem, nome, linha);
    } else {
        printf("ERRO: %s na linha %d\n", mensagem, linha);
    }
    exit(1);
}

static Tipo analisaIdentificador(No *no) {
    Simbolo *simbolo = pesquisaNome(no->lexema);
    if (simbolo == NULL) {
        erroSemantico(no->linha, "variavel nao declarada", no->lexema);
    }
    if (simbolo->classe == CLASSE_FUNCAO) {
        erroSemantico(no->linha, "funcao usada como variavel", no->lexema);
    }
    no->tipo = simbolo->tipo;
    return no->tipo;
}

static Tipo analisaIndice(No *no) {
    Simbolo *simbolo = pesquisaNome(no->lexema);
    if (simbolo == NULL) {
        erroSemantico(no->linha, "variavel nao declarada", no->lexema);
    }
    if (simbolo->classe == CLASSE_FUNCAO || !ehVetor(simbolo->tipo)) {
        erroSemantico(no->linha, "indice usado em nome que nao e vetor", no->lexema);
    }
    if (analisaExpressao(no->filho1) != TIPO_INT) {
        erroSemantico(no->linha, "indice de vetor deve ser do tipo int em", no->lexema);
    }
    no->tipo = tipoBase(simbolo->tipo);
    return no->tipo;
}

static Tipo analisaChamada(No *no) {
    Simbolo *funcao = pesquisaNome(no->lexema);
    Parametro *parametro;
    No *argumento;
    if (funcao == NULL) {
        erroSemantico(no->linha, "funcao nao declarada", no->lexema);
    }
    if (funcao->classe != CLASSE_FUNCAO) {
        erroSemantico(no->linha, "chamada de nome que nao e funcao", no->lexema);
    }
    parametro = funcao->parametros;
    argumento = no->filho1;
    while (argumento != NULL && parametro != NULL) {
        if (analisaExpressao(argumento) != parametro->tipo) {
            erroSemantico(argumento->linha, "tipo de argumento incompativel na chamada de", no->lexema);
        }
        argumento = argumento->proximo;
        parametro = parametro->proximo;
    }
    if (argumento != NULL || parametro != NULL) {
        erroSemantico(no->linha, "numero de argumentos incorreto na chamada de", no->lexema);
    }
    no->tipo = funcao->tipo;
    return no->tipo;
}

static Tipo analisaAtribuicao(No *no) {
    Tipo tipoEsquerdo = analisaExpressao(no->filho1);
    Tipo tipoDireito = analisaExpressao(no->filho2);
    if (tipoEsquerdo != tipoDireito) {
        erroSemantico(no->linha, "tipos incompativeis na atribuicao a", no->filho1->lexema);
    }
    no->tipo = tipoEsquerdo;
    return no->tipo;
}

static Tipo analisaExpressao(No *no) {
    Tipo tipoEsquerdo;
    Tipo tipoDireito;
    switch (no->especie) {
        case NO_INTEIRO:
            no->tipo = TIPO_INT;
            return no->tipo;
        case NO_CARACTERE:
            no->tipo = TIPO_CAR;
            return no->tipo;
        case NO_IDENTIFICADOR:
            return analisaIdentificador(no);
        case NO_INDICE:
            return analisaIndice(no);
        case NO_CHAMADA:
            return analisaChamada(no);
        case NO_ATRIBUICAO:
            return analisaAtribuicao(no);
        case NO_SOMA:
        case NO_SUBTRACAO:
        case NO_MULTIPLICACAO:
        case NO_DIVISAO:
            tipoEsquerdo = analisaExpressao(no->filho1);
            tipoDireito = analisaExpressao(no->filho2);
            if (tipoEsquerdo != TIPO_INT || tipoDireito != TIPO_INT) {
                erroSemantico(no->linha, "operador aritmetico exige operandos do tipo int", NULL);
            }
            no->tipo = TIPO_INT;
            return no->tipo;
        case NO_NEGATIVO:
            if (analisaExpressao(no->filho1) != TIPO_INT) {
                erroSemantico(no->linha, "menos unario exige operando do tipo int", NULL);
            }
            no->tipo = TIPO_INT;
            return no->tipo;
        case NO_OU:
        case NO_E:
            tipoEsquerdo = analisaExpressao(no->filho1);
            tipoDireito = analisaExpressao(no->filho2);
            if (tipoEsquerdo != TIPO_INT || tipoDireito != TIPO_INT) {
                erroSemantico(no->linha, "operador logico exige operandos do tipo int", NULL);
            }
            no->tipo = TIPO_INT;
            return no->tipo;
        case NO_NEGACAO:
            if (analisaExpressao(no->filho1) != TIPO_INT) {
                erroSemantico(no->linha, "negacao exige operando do tipo int", NULL);
            }
            no->tipo = TIPO_INT;
            return no->tipo;
        case NO_IGUAL:
        case NO_DIFERENTE:
        case NO_MENOR:
        case NO_MAIOR:
        case NO_MENORIGUAL:
        case NO_MAIORIGUAL:
            tipoEsquerdo = analisaExpressao(no->filho1);
            tipoDireito = analisaExpressao(no->filho2);
            if (ehVetor(tipoEsquerdo) || ehVetor(tipoDireito)) {
                erroSemantico(no->linha, "operador relacional nao pode ser aplicado a vetor", NULL);
            }
            if (tipoEsquerdo != tipoDireito) {
                erroSemantico(no->linha, "operador relacional exige operandos do mesmo tipo", NULL);
            }
            no->tipo = TIPO_INT;
            return no->tipo;
        default:
            erroSemantico(no->linha, "expressao invalida", NULL);
    }
    return TIPO_NENHUM;
}

static void analisaCondicao(No *condicao, const char *mensagem) {
    if (ehVetor(analisaExpressao(condicao))) {
        erroSemantico(condicao->linha, mensagem, NULL);
    }
}

static void analisaComando(No *no) {
    Tipo tipo;
    switch (no->especie) {
        case NO_VAZIO:
        case NO_NOVALINHA:
        case NO_ESCREVA_CADEIA:
            break;
        case NO_COMANDO_EXPRESSAO:
            analisaExpressao(no->filho1);
            break;
        case NO_RETORNE:
            if (funcaoAtual == NULL) {
                erroSemantico(no->linha, "comando retorne fora de funcao", NULL);
            }
            if (analisaExpressao(no->filho1) != funcaoAtual->tipo) {
                erroSemantico(no->linha, "tipo retornado diferente do tipo da funcao", funcaoAtual->nome);
            }
            break;
        case NO_LEIA:
            tipo = analisaExpressao(no->filho1);
            if (ehVetor(tipo)) {
                erroSemantico(no->linha, "leia exige variavel simples ou elemento de vetor em", no->filho1->lexema);
            }
            no->tipo = tipo;
            break;
        case NO_ESCREVA:
            if (ehVetor(analisaExpressao(no->filho1))) {
                erroSemantico(no->linha, "escreva exige expressao do tipo int ou car", NULL);
            }
            break;
        case NO_SE:
            analisaCondicao(no->filho1, "condicao do se nao pode ser vetor");
            analisaComando(no->filho2);
            if (no->filho3 != NULL) {
                analisaComando(no->filho3);
            }
            break;
        case NO_ENQUANTO:
            analisaCondicao(no->filho1, "condicao do enquanto nao pode ser vetor");
            analisaComando(no->filho2);
            break;
        case NO_BLOCO:
            analisaBloco(no, 0);
            break;
        default:
            erroSemantico(no->linha, "comando invalido", NULL);
    }
}

static void insereDeclaracoes(No *declaracao) {
    int posicao = 1;
    while (declaracao != NULL) {
        if (pesquisaEscopoAtual(declaracao->lexema) != NULL) {
            erroSemantico(declaracao->linha, "nome ja declarado neste escopo", declaracao->lexema);
        }
        if (ehVetor(declaracao->tipo) && declaracao->valor <= 0) {
            erroSemantico(declaracao->linha, "tamanho invalido para o vetor", declaracao->lexema);
        }
        insereVariavel(declaracao->lexema, declaracao->tipo, posicao);
        posicao++;
        declaracao = declaracao->proximo;
    }
}

static void analisaBloco(No *bloco, int reaproveitaEscopo) {
    int criouEscopo = bloco->filho1 != NULL && !reaproveitaEscopo;
    No *comando;
    if (criouEscopo) {
        empilhaEscopo();
    }
    insereDeclaracoes(bloco->filho1);
    for (comando = bloco->filho2; comando != NULL; comando = comando->proximo) {
        analisaComando(comando);
    }
    if (criouEscopo) {
        removeEscopo();
    }
}

static int contaParametros(No *parametro) {
    int quantidade = 0;
    while (parametro != NULL) {
        quantidade++;
        parametro = parametro->proximo;
    }
    return quantidade;
}

static void analisaFuncao(No *funcao) {
    No *parametro;
    int posicao = 1;
    if (pesquisaEscopoAtual(funcao->lexema) != NULL) {
        erroSemantico(funcao->linha, "nome ja declarado neste escopo", funcao->lexema);
    }
    funcaoAtual = insereFuncao(funcao->lexema, contaParametros(funcao->filho1), funcao->tipo);
    for (parametro = funcao->filho1; parametro != NULL; parametro = parametro->proximo) {
        adicionaParametroFuncao(funcaoAtual, parametro->lexema, parametro->tipo, posicao);
        posicao++;
    }
    empilhaEscopo();
    posicao = 1;
    for (parametro = funcao->filho1; parametro != NULL; parametro = parametro->proximo) {
        if (pesquisaEscopoAtual(parametro->lexema) != NULL) {
            erroSemantico(parametro->linha, "parametro repetido", parametro->lexema);
        }
        insereParametro(parametro->lexema, parametro->tipo, posicao);
        posicao++;
    }
    analisaBloco(funcao->filho2, 1);
    removeEscopo();
    funcaoAtual = NULL;
}

void analisaSemantica(No *programa) {
    No *funcao;
    iniciaPilha();
    empilhaEscopo();
    insereDeclaracoes(programa->filho1);
    for (funcao = programa->filho2; funcao != NULL; funcao = funcao->proximo) {
        analisaFuncao(funcao);
    }
    funcaoAtual = NULL;
    analisaBloco(programa->filho3, 0);
    eliminaPilha();
}
