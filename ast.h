/*
 * ast.h - Arvore sintatica abstrata (AST) da linguagem G-V2.
 *
 * A AST e a representacao intermediaria do programa fonte. Ela e montada
 * pelas acoes semanticas do Bison (g-v2.y) durante a analise sintatica e
 * depois e percorrida duas vezes: uma pelo analisador semantico
 * (semantico.c) e outra pelo gerador de codigo (codigo.c).
 *
 * Tipo: os quatro tipos da linguagem mais TIPO_NENHUM, usado em nos que
 * ainda nao foram anotados ou que nao tem tipo (comandos). Vetor de int e
 * vetor de car sao valores proprios do enum, entao comparar dois tipos e
 * sempre uma comparacao de inteiros.
 *
 * Especie: o que cada no representa. Ha nos de estrutura (programa,
 * funcao, parametro, bloco, declaracao), nos de comando e nos de expressao.
 *
 * No: um unico formato de no serve para a arvore inteira.
 *   especie  - o que o no representa
 *   linha    - linha do programa fonte, usada nas mensagens de erro
 *   lexema   - nome do identificador ou texto da cadeia de caracteres
 *   valor    - valor de constante, tamanho de vetor em uma declaracao ou
 *              numero da cadeia em um escreva de cadeia
 *   tipo     - tipo declarado (declaracao, parametro, funcao) ou tipo
 *              calculado pelo analisador semantico (expressoes)
 *   filho1, filho2, filho3 - subarvores, com significado por especie
 *   proximo  - proximo elemento quando o no faz parte de uma lista
 *              (declaracoes, parametros, funcoes, comandos, argumentos)
 *
 * Uso dos filhos em cada especie:
 *   NO_PROGRAMA          filho1 = declaracoes globais, filho2 = funcoes,
 *                        filho3 = bloco do principal
 *   NO_FUNCAO            lexema = nome, tipo = retorno,
 *                        filho1 = parametros, filho2 = bloco
 *   NO_PARAMETRO         lexema = nome, tipo = tipo do parametro
 *   NO_BLOCO             filho1 = declaracoes, filho2 = comandos
 *   NO_DECLARACAO        lexema = nome, tipo = tipo, valor = tamanho
 *   NO_COMANDO_EXPRESSAO filho1 = expressao
 *   NO_RETORNE           filho1 = expressao
 *   NO_LEIA              filho1 = identificador ou elemento de vetor
 *   NO_ESCREVA           filho1 = expressao
 *   NO_ESCREVA_CADEIA    lexema = cadeia com as aspas
 *   NO_SE                filho1 = condicao, filho2 = entao, filho3 = senao
 *   NO_ENQUANTO          filho1 = condicao, filho2 = corpo
 *   NO_ATRIBUICAO        filho1 = lado esquerdo, filho2 = valor
 *   operadores binarios  filho1 = operando esquerdo, filho2 = direito
 *   NO_NEGATIVO, NO_NEGACAO  filho1 = operando
 *   NO_IDENTIFICADOR     lexema = nome
 *   NO_INDICE            lexema = nome do vetor, filho1 = indice
 *   NO_CHAMADA           lexema = nome da funcao, filho1 = argumentos
 *   NO_INTEIRO, NO_CARACTERE  valor = valor da constante
 *
 * Funcoes: criaNo e criaBinario constroem nos; criaDeclaracao,
 * aplicaTipoDeclaracoes, criaParametro e criaFuncao montam as listas de
 * declaracoes, parametros e funcoes; anexaNoFim acrescenta um no ao final
 * de uma lista; valorCaractere converte o lexema de uma constante
 * caractere no seu codigo; ehVetor, tipoBase, tipoVetorDe e nomeTipo
 * trabalham com tipos; imprimeArvore mostra a arvore na tela;
 * liberaArvore devolve ao sistema a memoria de todos os nos.
 *
 * O lexema recebido por criaNo, criaDeclaracao, criaParametro e
 * criaFuncao e a copia feita pelo analisador lexico. O no passa a ser o
 * dono dessa copia e ela e liberada junto com ele.
 */
#ifndef AST_H
#define AST_H

typedef enum {
    TIPO_NENHUM,
    TIPO_INT,
    TIPO_CAR,
    TIPO_VETOR_INT,
    TIPO_VETOR_CAR
} Tipo;

typedef enum {
    NO_PROGRAMA,
    NO_FUNCAO,
    NO_PARAMETRO,
    NO_BLOCO,
    NO_DECLARACAO,
    NO_VAZIO,
    NO_COMANDO_EXPRESSAO,
    NO_RETORNE,
    NO_LEIA,
    NO_ESCREVA,
    NO_ESCREVA_CADEIA,
    NO_NOVALINHA,
    NO_SE,
    NO_ENQUANTO,
    NO_ATRIBUICAO,
    NO_OU,
    NO_E,
    NO_IGUAL,
    NO_DIFERENTE,
    NO_MENOR,
    NO_MAIOR,
    NO_MENORIGUAL,
    NO_MAIORIGUAL,
    NO_SOMA,
    NO_SUBTRACAO,
    NO_MULTIPLICACAO,
    NO_DIVISAO,
    NO_NEGATIVO,
    NO_NEGACAO,
    NO_IDENTIFICADOR,
    NO_INDICE,
    NO_CHAMADA,
    NO_INTEIRO,
    NO_CARACTERE
} Especie;

typedef struct No {
    Especie especie;
    int linha;
    char *lexema;
    int valor;
    Tipo tipo;
    struct No *filho1;
    struct No *filho2;
    struct No *filho3;
    struct No *proximo;
} No;

extern No *raiz;

No *criaNo(Especie especie, int linha, char *lexema);
No *criaBinario(Especie especie, No *esquerdo, No *direito);
No *criaDeclaracao(char *nome, int linha, int ehVetorDeclarado, int tamanho, No *resto);
No *aplicaTipoDeclaracoes(No *lista, Tipo base, No *seguinte);
No *criaParametro(char *nome, int linha, Tipo tipo, No *resto);
No *criaFuncao(char *nome, int linha, No *parametros, Tipo retorno, No *bloco, No *resto);
No *anexaNoFim(No *lista, No *novo);
int valorCaractere(const char *lexema);
int ehVetor(Tipo tipo);
Tipo tipoBase(Tipo tipo);
Tipo tipoVetorDe(Tipo base);
const char *nomeTipo(Tipo tipo);
void imprimeArvore(No *no, int nivel);
void liberaArvore(No *no);

#endif
