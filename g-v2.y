/*
 * g-v2.y - Analisador sintatico da linguagem G-V2 (entrada do Bison).
 *
 * O Bison gera, a partir deste arquivo, a funcao yyparse(), um analisador
 * ascendente LALR(1). As producoes sao as do enunciado e nao geram nenhum
 * conflito. Cada producao tem uma acao semantica que monta o pedaco
 * correspondente da arvore sintatica abstrata (AST), definida em ast.h.
 * Ao final, a variavel global raiz aponta para o no do programa inteiro.
 *
 * Valores semanticos (%union):
 *   simbolo - token com lexema e linha, preenchido pelo analisador lexico
 *   no      - ponteiro para um no da AST (nao terminais)
 *   tipo    - tipo basico reconhecido pelo nao terminal Tipo
 *
 * Nas acoes, $$ e o valor do lado esquerdo da producao e $1, $2, ... sao
 * os valores dos simbolos do lado direito. Sao todos atributos
 * sintetizados: o no do pai e montado a partir dos nos dos filhos.
 *
 * Estrutura do programa: Programa junta as tres partes (variaveis
 * globais, funcoes e principal) em um no NO_PROGRAMA. As secoes global e
 * funcao sao opcionais e viram listas vazias quando nao existem.
 *
 * Declaracoes: ListVar cria um no por nome, anotando se e vetor e qual o
 * tamanho. O tipo vem depois da lista, entao ListaDeclVar chama
 * aplicaTipoDeclaracoes para gravar o tipo em todos os nomes e encadear
 * com as declaracoes seguintes. O resultado e uma lista unica de
 * declaracoes por secao.
 *
 * Funcoes: DeclFunc e ListaFuncoes produzem uma lista de nos NO_FUNCAO,
 * cada um com nome, tipo de retorno, lista de parametros e bloco. Um
 * parametro escrito com colchetes vazios e um vetor.
 *
 * Blocos: um bloco pode ter uma secao de declaracoes entre colchetes
 * antes da lista de comandos. O no NO_BLOCO guarda as declaracoes em
 * filho1 e os comandos em filho2.
 *
 * Comandos: cada comando vira um no, e a lista de comandos e encadeada
 * pelo campo proximo.
 *
 * Expressoes: a precedencia e a associatividade dos operadores vem da
 * propria gramatica. Cada nivel (OrExpr, AndExpr, EqExpr, DesigExpr,
 * AddExpr, MulExpr, UnExpr, PrimExpr) corresponde a um grau de
 * precedencia, do menor para o maior, e a recursao a esquerda faz os
 * operadores binarios associarem a esquerda. A atribuicao e recursiva a
 * direita, entao "a = b = 1" atribui primeiro a b.
 *
 * LValueExpr e o lado esquerdo de uma atribuicao ou o alvo de um leia:
 * uma variavel simples (NO_IDENTIFICADOR) ou um elemento de vetor
 * (NO_INDICE). Em PrimExpr aparecem tambem a chamada de funcao
 * (NO_CHAMADA), com os argumentos encadeados na ordem em que foram
 * escritos, e as constantes.
 *
 * Lexemas: o analisador lexico entrega uma copia do texto de cada
 * identificador, constante e cadeia. Quando o lexema vai para um no da
 * arvore, o no passa a ser o dono da copia. Quando so o valor interessa
 * (constantes e tamanho de vetor), a acao libera a copia com free.
 *
 * yyerror e chamada pelo analisador quando ha erro sintatico. Ela imprime
 * "ERRO: ", o token em que o erro foi percebido (yytext, o ultimo lexema
 * lido pelo analisador lexico) e a linha. A compilacao termina porque
 * yyparse devolve um valor diferente de zero.
 */
%code requires {
#include "ast.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

extern int yylineno;
extern char *yytext;
extern int yylex(void);
void yyerror(const char *mensagem);
%}

%union {
    struct {
        char *lexema;
        int linha;
    } simbolo;
    No *no;
    Tipo tipo;
}

%token <simbolo> GLOBAL FUNCAO PRINCIPAL RETORNE LEIA ESCREVA NOVALINHA SE ENQUANTO
%token <simbolo> IDENTIFICADOR CADEIACARACTERES CARCONST INTCONST
%token INT CAR ENTAO SENAO FIMSE
%token OU E IGUAL DIFERENTE MAIORIGUAL MENORIGUAL

%type <no> Programa DeclVarGlobais VarSection ListaDeclVar ListVar
%type <no> DeclFunc ListaFuncoes ListaParametros ListaParametrosTail
%type <no> DeclPrograma Bloco ListaComando Comando
%type <no> Expr LValueExpr OrExpr AndExpr EqExpr DesigExpr
%type <no> AddExpr MulExpr UnExpr PrimExpr ListExpr
%type <tipo> Tipo

%start Programa

%%

Programa
    : DeclVarGlobais DeclFunc DeclPrograma
        {
            raiz = criaNo(NO_PROGRAMA, 1, NULL);
            raiz->filho1 = $1;
            raiz->filho2 = $2;
            raiz->filho3 = $3;
            $$ = raiz;
        }
    ;

DeclVarGlobais
    : GLOBAL VarSection
        { $$ = $2; }
    | %empty
        { $$ = NULL; }
    ;

VarSection
    : '[' ListaDeclVar ']'
        { $$ = $2; }
    ;

ListaDeclVar
    : ListVar ':' Tipo ';' ListaDeclVar
        { $$ = aplicaTipoDeclaracoes($1, $3, $5); }
    | ListVar ':' Tipo ';'
        { $$ = aplicaTipoDeclaracoes($1, $3, NULL); }
    ;

ListVar
    : IDENTIFICADOR ',' ListVar
        { $$ = criaDeclaracao($1.lexema, $1.linha, 0, 0, $3); }
    | IDENTIFICADOR '[' INTCONST ']' ',' ListVar
        {
            $$ = criaDeclaracao($1.lexema, $1.linha, 1, atoi($3.lexema), $6);
            free($3.lexema);
        }
    | IDENTIFICADOR
        { $$ = criaDeclaracao($1.lexema, $1.linha, 0, 0, NULL); }
    | IDENTIFICADOR '[' INTCONST ']'
        {
            $$ = criaDeclaracao($1.lexema, $1.linha, 1, atoi($3.lexema), NULL);
            free($3.lexema);
        }
    ;

DeclFunc
    : FUNCAO '[' IDENTIFICADOR '(' ListaParametros ')' ':' Tipo Bloco ListaFuncoes ']'
        { $$ = criaFuncao($3.lexema, $3.linha, $5, $8, $9, $10); }
    | %empty
        { $$ = NULL; }
    ;

ListaFuncoes
    : IDENTIFICADOR '(' ListaParametros ')' ':' Tipo Bloco ListaFuncoes
        { $$ = criaFuncao($1.lexema, $1.linha, $3, $6, $7, $8); }
    | %empty
        { $$ = NULL; }
    ;

ListaParametros
    : ListaParametrosTail
        { $$ = $1; }
    | %empty
        { $$ = NULL; }
    ;

ListaParametrosTail
    : IDENTIFICADOR ':' Tipo
        { $$ = criaParametro($1.lexema, $1.linha, $3, NULL); }
    | IDENTIFICADOR '[' ']' ':' Tipo
        { $$ = criaParametro($1.lexema, $1.linha, tipoVetorDe($5), NULL); }
    | IDENTIFICADOR ':' Tipo ',' ListaParametrosTail
        { $$ = criaParametro($1.lexema, $1.linha, $3, $5); }
    | IDENTIFICADOR '[' ']' ':' Tipo ',' ListaParametrosTail
        { $$ = criaParametro($1.lexema, $1.linha, tipoVetorDe($5), $7); }
    ;

DeclPrograma
    : PRINCIPAL Bloco
        { $$ = $2; }
    ;

Bloco
    : '{' ListaComando '}'
        {
            $$ = criaNo(NO_BLOCO, $2->linha, NULL);
            $$->filho2 = $2;
        }
    | VarSection '{' ListaComando '}'
        {
            $$ = criaNo(NO_BLOCO, $1->linha, NULL);
            $$->filho1 = $1;
            $$->filho2 = $3;
        }
    ;

Tipo
    : INT
        { $$ = TIPO_INT; }
    | CAR
        { $$ = TIPO_CAR; }
    ;

ListaComando
    : Comando
        { $$ = $1; }
    | Comando ListaComando
        {
            $1->proximo = $2;
            $$ = $1;
        }
    ;

Comando
    : ';'
        { $$ = criaNo(NO_VAZIO, yylineno, NULL); }
    | Expr ';'
        {
            $$ = criaNo(NO_COMANDO_EXPRESSAO, $1->linha, NULL);
            $$->filho1 = $1;
        }
    | RETORNE Expr ';'
        {
            $$ = criaNo(NO_RETORNE, $1.linha, NULL);
            $$->filho1 = $2;
        }
    | LEIA LValueExpr ';'
        {
            $$ = criaNo(NO_LEIA, $1.linha, NULL);
            $$->filho1 = $2;
        }
    | ESCREVA Expr ';'
        {
            $$ = criaNo(NO_ESCREVA, $1.linha, NULL);
            $$->filho1 = $2;
        }
    | ESCREVA CADEIACARACTERES ';'
        { $$ = criaNo(NO_ESCREVA_CADEIA, $1.linha, $2.lexema); }
    | NOVALINHA ';'
        { $$ = criaNo(NO_NOVALINHA, $1.linha, NULL); }
    | SE '(' Expr ')' ENTAO Comando FIMSE
        {
            $$ = criaNo(NO_SE, $1.linha, NULL);
            $$->filho1 = $3;
            $$->filho2 = $6;
        }
    | SE '(' Expr ')' ENTAO Comando SENAO Comando FIMSE
        {
            $$ = criaNo(NO_SE, $1.linha, NULL);
            $$->filho1 = $3;
            $$->filho2 = $6;
            $$->filho3 = $8;
        }
    | ENQUANTO '(' Expr ')' Comando
        {
            $$ = criaNo(NO_ENQUANTO, $1.linha, NULL);
            $$->filho1 = $3;
            $$->filho2 = $5;
        }
    | Bloco
        { $$ = $1; }
    ;

Expr
    : LValueExpr '=' Expr
        {
            $$ = criaNo(NO_ATRIBUICAO, $1->linha, NULL);
            $$->filho1 = $1;
            $$->filho2 = $3;
        }
    | OrExpr
        { $$ = $1; }
    ;

LValueExpr
    : IDENTIFICADOR '[' Expr ']'
        {
            $$ = criaNo(NO_INDICE, $1.linha, $1.lexema);
            $$->filho1 = $3;
        }
    | IDENTIFICADOR
        { $$ = criaNo(NO_IDENTIFICADOR, $1.linha, $1.lexema); }
    ;

OrExpr
    : OrExpr OU AndExpr
        { $$ = criaBinario(NO_OU, $1, $3); }
    | AndExpr
        { $$ = $1; }
    ;

AndExpr
    : AndExpr E EqExpr
        { $$ = criaBinario(NO_E, $1, $3); }
    | EqExpr
        { $$ = $1; }
    ;

EqExpr
    : EqExpr IGUAL DesigExpr
        { $$ = criaBinario(NO_IGUAL, $1, $3); }
    | EqExpr DIFERENTE DesigExpr
        { $$ = criaBinario(NO_DIFERENTE, $1, $3); }
    | DesigExpr
        { $$ = $1; }
    ;

DesigExpr
    : DesigExpr '<' AddExpr
        { $$ = criaBinario(NO_MENOR, $1, $3); }
    | DesigExpr '>' AddExpr
        { $$ = criaBinario(NO_MAIOR, $1, $3); }
    | DesigExpr MAIORIGUAL AddExpr
        { $$ = criaBinario(NO_MAIORIGUAL, $1, $3); }
    | DesigExpr MENORIGUAL AddExpr
        { $$ = criaBinario(NO_MENORIGUAL, $1, $3); }
    | AddExpr
        { $$ = $1; }
    ;

AddExpr
    : AddExpr '+' MulExpr
        { $$ = criaBinario(NO_SOMA, $1, $3); }
    | AddExpr '-' MulExpr
        { $$ = criaBinario(NO_SUBTRACAO, $1, $3); }
    | MulExpr
        { $$ = $1; }
    ;

MulExpr
    : MulExpr '*' UnExpr
        { $$ = criaBinario(NO_MULTIPLICACAO, $1, $3); }
    | MulExpr '/' UnExpr
        { $$ = criaBinario(NO_DIVISAO, $1, $3); }
    | UnExpr
        { $$ = $1; }
    ;

UnExpr
    : '-' PrimExpr
        {
            $$ = criaNo(NO_NEGATIVO, $2->linha, NULL);
            $$->filho1 = $2;
        }
    | '!' PrimExpr
        {
            $$ = criaNo(NO_NEGACAO, $2->linha, NULL);
            $$->filho1 = $2;
        }
    | PrimExpr
        { $$ = $1; }
    ;

PrimExpr
    : IDENTIFICADOR '(' ListExpr ')'
        {
            $$ = criaNo(NO_CHAMADA, $1.linha, $1.lexema);
            $$->filho1 = $3;
        }
    | IDENTIFICADOR '(' ')'
        { $$ = criaNo(NO_CHAMADA, $1.linha, $1.lexema); }
    | IDENTIFICADOR '[' Expr ']'
        {
            $$ = criaNo(NO_INDICE, $1.linha, $1.lexema);
            $$->filho1 = $3;
        }
    | IDENTIFICADOR
        { $$ = criaNo(NO_IDENTIFICADOR, $1.linha, $1.lexema); }
    | CARCONST
        {
            $$ = criaNo(NO_CARACTERE, $1.linha, NULL);
            $$->valor = valorCaractere($1.lexema);
            free($1.lexema);
        }
    | INTCONST
        {
            $$ = criaNo(NO_INTEIRO, $1.linha, NULL);
            $$->valor = atoi($1.lexema);
            free($1.lexema);
        }
    | '(' Expr ')'
        { $$ = $2; }
    ;

ListExpr
    : Expr
        { $$ = $1; }
    | ListExpr ',' Expr
        { $$ = anexaNoFim($1, $3); }
    ;

%%

void yyerror(const char *mensagem) {
    (void) mensagem;
    if (yytext[0] == '\0') {
        printf("ERRO: erro sintatico no fim do arquivo na linha %d\n", yylineno);
    } else {
        printf("ERRO: erro sintatico proximo de '%s' na linha %d\n", yytext, yylineno);
    }
}
