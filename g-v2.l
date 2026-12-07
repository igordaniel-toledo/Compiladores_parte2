/*
 * g-v2.l - Analisador lexico da linguagem G-V2 (entrada do Flex).
 *
 * O Flex gera, a partir deste arquivo, a funcao yylex(), chamada pelo
 * analisador sintatico sempre que ele precisa do proximo token.
 *
 * Opcoes: noyywrap dispensa a funcao yywrap (ha um unico arquivo de
 * entrada), yylineno faz o Flex contar as linhas, e nounput e noinput
 * evitam funcoes geradas que nao sao usadas.
 *
 * YY_USER_ACTION e executada antes da acao de cada regra e guarda em
 * yylval a linha do token. Assim todo no da arvore sabe a linha em que
 * apareceu no programa fonte, o que e usado nas mensagens de erro.
 *
 * Comentarios: comecam com barra-asterisco e terminam com asterisco-barra,
 * podendo ocupar varias linhas. Sao tratados com a condicao de inicio
 * exclusiva COMENTARIO: ao encontrar a abertura o analisador entra nessa
 * condicao, descarta tudo ate o fechamento e volta a condicao INITIAL. Se
 * o arquivo acabar dentro de um comentario, o erro COMENTARIO NAO TERMINA
 * e reportado.
 *
 * Palavras reservadas: aparecem antes da regra de identificador. Como o
 * Flex escolhe a regra que casa com o maior lexema e, em caso de empate, a
 * que vem primeiro, "senao" e reconhecida como palavra reservada e
 * "senaox" como identificador.
 *
 * Tokens com lexema: IDENTIFICADOR, INTCONST, CADEIACARACTERES e CARCONST
 * copiam o texto encontrado para yylval, pois o analisador sintatico
 * precisa dele para montar a arvore.
 *
 * INTCONST e reconhecida sem sinal. O sinal de menos e tratado pela
 * gramatica (producao UnExpr), porque se o analisador lexico aceitasse o
 * sinal como parte da constante, a expressao "a-1" seria lida como os
 * tokens "a" e "-1" e causaria erro sintatico.
 *
 * CADEIACARACTERES comeca e termina com aspas na mesma linha. Uma cadeia
 * que nao fecha antes do fim da linha gera o erro CADEIA DE CARACTERES
 * OCUPA MAIS DE UMA LINHA.
 *
 * CARCONST e um caractere entre apostrofos, podendo ser uma sequencia de
 * escape formada por barra invertida e um caractere.
 *
 * Simbolos de um unico caractere sao devolvidos com o proprio codigo do
 * caractere, que e como a gramatica os referencia (por exemplo '[').
 *
 * Qualquer outro caractere gera o erro CARACTERE INVALIDO.
 *
 * Erros lexicos: imprimem "ERRO: ", a mensagem e o numero da linha, e
 * encerram a compilacao.
 */
%option noyywrap yylineno nounput noinput

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "g-v2.tab.h"

#define YY_USER_ACTION yylval.simbolo.linha = yylineno;
%}

%x COMENTARIO

%%

[ \t\r\n]+                  { }

"/*"                        { BEGIN(COMENTARIO); }
<COMENTARIO>"*/"            { BEGIN(INITIAL); }
<COMENTARIO>[^*\n]+         { }
<COMENTARIO>"*"             { }
<COMENTARIO>\n              { }
<COMENTARIO><<EOF>>         { printf("ERRO: COMENTÁRIO NAO TERMINA %d\n", yylineno); exit(1); }

"global"                    { return GLOBAL; }
"funcao"                    { return FUNCAO; }
"principal"                 { return PRINCIPAL; }
"int"                       { return INT; }
"car"                       { return CAR; }
"retorne"                   { return RETORNE; }
"leia"                      { return LEIA; }
"escreva"                   { return ESCREVA; }
"novalinha"                 { return NOVALINHA; }
"se"                        { return SE; }
"entao"                     { return ENTAO; }
"senao"                     { return SENAO; }
"fimse"                     { return FIMSE; }
"enquanto"                  { return ENQUANTO; }

"||"                        { return OU; }
"&"                         { return E; }
"=="                        { return IGUAL; }
"!="                        { return DIFERENTE; }
">="                        { return MAIORIGUAL; }
"<="                        { return MENORIGUAL; }

[A-Za-z_][A-Za-z0-9_]*      { yylval.simbolo.lexema = strdup(yytext); return IDENTIFICADOR; }
[0-9]+                      { yylval.simbolo.lexema = strdup(yytext); return INTCONST; }
\"[^"\n]*\"                 { yylval.simbolo.lexema = strdup(yytext); return CADEIACARACTERES; }
\"[^"\n]*                   { printf("ERRO: CADEIA DE CARACTERES OCUPA MAIS DE UMA LINHA %d\n", yylineno); exit(1); }
\'(\\.|[^\\'\n])\'          { yylval.simbolo.lexema = strdup(yytext); return CARCONST; }

[{}\[\];:,=<>+*/!()-]       { return yytext[0]; }

.                           { printf("ERRO: CARACTERE INVÁLIDO %d\n", yylineno); exit(1); }

%%
