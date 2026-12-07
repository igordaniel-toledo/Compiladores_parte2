/*
 * codigo.c - Gerador de codigo MIPS da linguagem G-V2.
 *
 * Faz um segundo percurso na arvore sintatica abstrata, agora para
 * escrever o programa em linguagem de montagem MIPS. Como o programa ja
 * passou pela analise semantica, a pilha de tabelas de simbolos e
 * reconstruida aqui apenas para saber onde cada variavel mora na memoria.
 *
 * ESTRUTURA DO ARQUIVO GERADO
 *   .data   variaveis globais e depois as cadeias de caracteres
 *   .text   rotulo main (o principal) e depois as funcoes
 * O principal vem primeiro porque o MARS comeca a executar na primeira
 * instrucao da secao de texto. Ele termina com a chamada de sistema 10
 * (encerrar), entao a execucao nunca entra nas funcoes sem um jal.
 *
 * ROTULOS
 * Todo rotulo tem um prefixo, para nunca coincidir com o nome de uma
 * instrucao nem com outro rotulo:
 *   g_nome  variavel global
 *   d_nome  area de dados de um vetor global
 *   f_nome  entrada de uma funcao
 *   r_nome  saida de uma funcao
 *   s_N     cadeia de caracteres numero N
 *   L_N_... rotulos de desvio dos comandos se e enquanto
 *
 * TAMANHO DOS DADOS
 * Toda variavel simples ocupa uma palavra de 4 bytes, seja int ou car.
 * Cada elemento de vetor tambem ocupa 4 bytes.
 *
 * VETORES
 * Um vetor e sempre um ponteiro (uma palavra) que guarda o endereco do
 * primeiro elemento, mais a area de dados. Na declaracao de um vetor de n
 * elementos sao reservadas n palavras de dados e uma palavra para o
 * ponteiro, que ja e inicializado apontando para os dados. Um parametro
 * vetor e apenas o ponteiro, recebido de quem chamou. Com isso:
 *   - v[i] e sempre "carrega o ponteiro, soma i*4, acessa", seja v local,
 *     global ou parametro (geraEnderecoElemento);
 *   - passar um vetor como argumento e empilhar o valor do ponteiro, o
 *     que da a passagem por referencia pedida no enunciado;
 *   - atribuir um vetor a outro e copiar o ponteiro.
 *
 * EXPRESSOES
 * geraExpressao deixa o valor da expressao no registrador $t0. Para um
 * operador binario, calcula o operando esquerdo, empilha, calcula o
 * direito, desempilha o esquerdo em $t1 e aplica a operacao. Usar a pilha
 * para os valores intermediarios faz o esquema funcionar com expressoes
 * de qualquer profundidade e com chamadas de funcao no meio. Operadores
 * relacionais e logicos produzem 1 (verdadeiro) ou 0 (falso). Os dois
 * operandos de um operador logico sao sempre avaliados.
 *
 * REGISTRO DE ATIVACAO (FRAME)
 * Quem chama avalia os argumentos da esquerda para a direita e empilha
 * cada um. A funcao chamada salva $ra e o $fp antigo e faz $fp apontar
 * para o topo da pilha. A partir de $fp:
 *   8 + 4*(n - i)($fp)   parametro i de n (o primeiro tem o maior endereco)
 *   4($fp)               endereco de retorno ($ra)
 *   0($fp)               $fp de quem chamou
 *   -4($fp), -8($fp)...  variaveis locais
 *   abaixo               valores intermediarios e argumentos de chamadas
 * O deslocamento de um parametro sai da posicao guardada na tabela de
 * simbolos. bytesLocais conta quantos bytes de variaveis locais estao
 * reservados no frame atual: cresce na entrada de um bloco com
 * declaracoes e diminui na saida.
 *
 * CHAMADA E RETORNO
 * Chamada: empilha os argumentos, executa jal f_nome, remove os
 * argumentos da pilha e copia o resultado de $v0 para $t0.
 * Retorne: calcula a expressao, copia para $v0 e desvia para r_nome, que
 * restaura $sp a partir de $fp, recupera $fp e $ra e executa jr $ra. Como
 * $sp e restaurado a partir de $fp, o retorne funciona de dentro de
 * qualquer bloco aninhado. Cada chamada cria o seu frame, e por isso a
 * recursao funciona.
 *
 * COMANDOS
 *   leia      chamada de sistema 5 (inteiro) ou 12 (caractere)
 *   escreva   chamada de sistema 1 (inteiro), 11 (caractere) ou 4 (cadeia)
 *   novalinha escreve o caractere de codigo 10
 *   se        desvia para o senao quando a condicao vale zero
 *   enquanto  testa a condicao no inicio e desvia para o fim quando zero
 *
 * CONSTANTES GRANDES
 * As instrucoes addiu, lw e sw aceitam apenas constantes de 16 bits
 * (de -32768 a 32767). Quando um frame tem vetores grandes, o tamanho a
 * reservar ou o deslocamento de uma variavel pode passar desse limite.
 * Nesses casos a constante e carregada antes no registrador $t2 com li,
 * e a operacao e feita com registradores (somaConstante e acessaFrame).
 *
 * FUNCOES DESTE ARQUIVO
 *   emite                    escreve uma linha no arquivo de saida
 *   cabeEmImediato           diz se uma constante cabe em 16 bits
 *   somaConstante            soma uma constante a um registrador
 *   acessaFrame              le ou grava uma posicao relativa a $fp
 *   empilha, desempilha      guardam e recuperam um registrador na pilha
 *   carregaVariavel          $t0 recebe o conteudo de uma variavel
 *   guardaVariavel           uma variavel recebe o conteudo de um registrador
 *   geraEnderecoElemento     $t0 recebe o endereco de v[i]
 *   geraChamada              codigo de uma chamada de funcao
 *   geraAtribuicao           codigo de uma atribuicao
 *   geraOperacaoBinaria      instrucoes de um operador binario
 *   geraExpressao            codigo de uma expressao
 *   geraLeia, geraSe, geraEnquanto, geraComando   codigo dos comandos
 *   reservaDeclaracoes       reserva espaco para as variaveis de um bloco
 *   geraBloco                codigo de um bloco
 *   geraFuncao               codigo de uma funcao, com entrada e saida
 *   geraGlobais              secao de dados das variaveis globais
 *   geraCadeias              secao de dados das cadeias de caracteres
 *   geraCodigo               ponto de entrada do gerador
 */
#include <stdarg.h>
#include <stdio.h>
#include "codigo.h"
#include "tabela.h"

static FILE *saida;
static int bytesLocais;
static int contadorRotulos;
static int contadorCadeias;
static const char *nomeFuncaoAtual;

static void geraExpressao(No *no);
static void geraComando(No *no);
static void geraBloco(No *bloco, int reaproveitaEscopo);

static void emite(const char *formato, ...) {
    va_list argumentos;
    va_start(argumentos, formato);
    vfprintf(saida, formato, argumentos);
    va_end(argumentos);
    fputc('\n', saida);
}

static int cabeEmImediato(int valor) {
    return valor >= -32768 && valor <= 32767;
}

static void somaConstante(const char *destino, const char *origem, int valor) {
    if (cabeEmImediato(valor)) {
        emite("  addiu %s, %s, %d", destino, origem, valor);
    } else {
        emite("  li $t2, %d", valor);
        emite("  addu %s, %s, $t2", destino, origem);
    }
}

static void acessaFrame(const char *instrucao, const char *registrador, int deslocamento) {
    if (cabeEmImediato(deslocamento)) {
        emite("  %s %s, %d($fp)", instrucao, registrador, deslocamento);
    } else {
        emite("  li $t2, %d", deslocamento);
        emite("  addu $t2, $fp, $t2");
        emite("  %s %s, 0($t2)", instrucao, registrador);
    }
}

static void empilha(const char *registrador) {
    emite("  addiu $sp, $sp, -4");
    emite("  sw %s, 0($sp)", registrador);
}

static void desempilha(const char *registrador) {
    emite("  lw %s, 0($sp)", registrador);
    emite("  addiu $sp, $sp, 4");
}

static void carregaVariavel(Simbolo *simbolo, const char *registrador) {
    if (simbolo->global) {
        emite("  lw %s, g_%s", registrador, simbolo->nome);
    } else {
        acessaFrame("lw", registrador, simbolo->deslocamento);
    }
}

static void guardaVariavel(Simbolo *simbolo, const char *registrador) {
    if (simbolo->global) {
        emite("  sw %s, g_%s", registrador, simbolo->nome);
    } else {
        acessaFrame("sw", registrador, simbolo->deslocamento);
    }
}

static void geraEnderecoElemento(No *no) {
    geraExpressao(no->filho1);
    emite("  sll $t0, $t0, 2");
    carregaVariavel(pesquisaNome(no->lexema), "$t1");
    emite("  addu $t0, $t1, $t0");
}

static void geraChamada(No *no) {
    No *argumento;
    int quantidade = 0;
    for (argumento = no->filho1; argumento != NULL; argumento = argumento->proximo) {
        geraExpressao(argumento);
        empilha("$t0");
        quantidade++;
    }
    emite("  jal f_%s", no->lexema);
    if (quantidade > 0) {
        somaConstante("$sp", "$sp", 4 * quantidade);
    }
    emite("  move $t0, $v0");
}

static void geraAtribuicao(No *no) {
    No *alvo = no->filho1;
    if (alvo->especie == NO_INDICE) {
        geraEnderecoElemento(alvo);
        empilha("$t0");
        geraExpressao(no->filho2);
        desempilha("$t1");
        emite("  sw $t0, 0($t1)");
    } else {
        geraExpressao(no->filho2);
        guardaVariavel(pesquisaNome(alvo->lexema), "$t0");
    }
}

static void geraOperacaoBinaria(Especie especie) {
    switch (especie) {
        case NO_SOMA:
            emite("  addu $t0, $t1, $t0");
            break;
        case NO_SUBTRACAO:
            emite("  subu $t0, $t1, $t0");
            break;
        case NO_MULTIPLICACAO:
            emite("  mul $t0, $t1, $t0");
            break;
        case NO_DIVISAO:
            emite("  div $t1, $t0");
            emite("  mflo $t0");
            break;
        case NO_MENOR:
            emite("  slt $t0, $t1, $t0");
            break;
        case NO_MAIOR:
            emite("  slt $t0, $t0, $t1");
            break;
        case NO_MENORIGUAL:
            emite("  slt $t0, $t0, $t1");
            emite("  xori $t0, $t0, 1");
            break;
        case NO_MAIORIGUAL:
            emite("  slt $t0, $t1, $t0");
            emite("  xori $t0, $t0, 1");
            break;
        case NO_IGUAL:
            emite("  xor $t0, $t1, $t0");
            emite("  sltiu $t0, $t0, 1");
            break;
        case NO_DIFERENTE:
            emite("  xor $t0, $t1, $t0");
            emite("  sltu $t0, $zero, $t0");
            break;
        case NO_OU:
            emite("  or $t0, $t1, $t0");
            emite("  sltu $t0, $zero, $t0");
            break;
        case NO_E:
            emite("  sltu $t1, $zero, $t1");
            emite("  sltu $t0, $zero, $t0");
            emite("  and $t0, $t1, $t0");
            break;
        default:
            break;
    }
}

static void geraExpressao(No *no) {
    switch (no->especie) {
        case NO_INTEIRO:
        case NO_CARACTERE:
            emite("  li $t0, %d", no->valor);
            break;
        case NO_IDENTIFICADOR:
            carregaVariavel(pesquisaNome(no->lexema), "$t0");
            break;
        case NO_INDICE:
            geraEnderecoElemento(no);
            emite("  lw $t0, 0($t0)");
            break;
        case NO_CHAMADA:
            geraChamada(no);
            break;
        case NO_ATRIBUICAO:
            geraAtribuicao(no);
            break;
        case NO_NEGATIVO:
            geraExpressao(no->filho1);
            emite("  subu $t0, $zero, $t0");
            break;
        case NO_NEGACAO:
            geraExpressao(no->filho1);
            emite("  sltiu $t0, $t0, 1");
            break;
        default:
            geraExpressao(no->filho1);
            empilha("$t0");
            geraExpressao(no->filho2);
            desempilha("$t1");
            geraOperacaoBinaria(no->especie);
            break;
    }
}

static void geraLeia(No *no) {
    No *alvo = no->filho1;
    int servico = no->tipo == TIPO_CAR ? 12 : 5;
    if (alvo->especie == NO_INDICE) {
        geraEnderecoElemento(alvo);
        emite("  li $v0, %d", servico);
        emite("  syscall");
        emite("  sw $v0, 0($t0)");
    } else {
        emite("  li $v0, %d", servico);
        emite("  syscall");
        guardaVariavel(pesquisaNome(alvo->lexema), "$v0");
    }
}

static void geraSe(No *no) {
    int rotulo = contadorRotulos++;
    geraExpressao(no->filho1);
    emite("  beq $t0, $zero, L_%d_senao", rotulo);
    geraComando(no->filho2);
    emite("  j L_%d_fim", rotulo);
    emite("L_%d_senao:", rotulo);
    if (no->filho3 != NULL) {
        geraComando(no->filho3);
    }
    emite("L_%d_fim:", rotulo);
}

static void geraEnquanto(No *no) {
    int rotulo = contadorRotulos++;
    emite("L_%d_inicio:", rotulo);
    geraExpressao(no->filho1);
    emite("  beq $t0, $zero, L_%d_fim", rotulo);
    geraComando(no->filho2);
    emite("  j L_%d_inicio", rotulo);
    emite("L_%d_fim:", rotulo);
}

static void geraComando(No *no) {
    switch (no->especie) {
        case NO_COMANDO_EXPRESSAO:
            geraExpressao(no->filho1);
            break;
        case NO_RETORNE:
            geraExpressao(no->filho1);
            emite("  move $v0, $t0");
            emite("  j r_%s", nomeFuncaoAtual);
            break;
        case NO_LEIA:
            geraLeia(no);
            break;
        case NO_ESCREVA:
            geraExpressao(no->filho1);
            emite("  move $a0, $t0");
            emite("  li $v0, %d", no->filho1->tipo == TIPO_CAR ? 11 : 1);
            emite("  syscall");
            break;
        case NO_ESCREVA_CADEIA:
            emite("  la $a0, s_%d", no->valor);
            emite("  li $v0, 4");
            emite("  syscall");
            break;
        case NO_NOVALINHA:
            emite("  li $a0, 10");
            emite("  li $v0, 11");
            emite("  syscall");
            break;
        case NO_SE:
            geraSe(no);
            break;
        case NO_ENQUANTO:
            geraEnquanto(no);
            break;
        case NO_BLOCO:
            geraBloco(no, 0);
            break;
        default:
            break;
    }
}

static int reservaDeclaracoes(No *declaracoes) {
    No *declaracao;
    Simbolo *simbolo;
    int reservado = 0;
    int posicao = 1;
    for (declaracao = declaracoes; declaracao != NULL; declaracao = declaracao->proximo) {
        simbolo = insereVariavel(declaracao->lexema, declaracao->tipo, posicao);
        bytesLocais += 4;
        reservado += 4;
        simbolo->deslocamento = -bytesLocais;
        if (ehVetor(declaracao->tipo)) {
            bytesLocais += 4 * declaracao->valor;
            reservado += 4 * declaracao->valor;
        }
        posicao++;
    }
    if (reservado > 0) {
        somaConstante("$sp", "$sp", -reservado);
    }
    for (declaracao = declaracoes; declaracao != NULL; declaracao = declaracao->proximo) {
        if (ehVetor(declaracao->tipo)) {
            simbolo = pesquisaEscopoAtual(declaracao->lexema);
            somaConstante("$t0", "$fp", simbolo->deslocamento - 4 * declaracao->valor);
            acessaFrame("sw", "$t0", simbolo->deslocamento);
        }
    }
    return reservado;
}

static void geraBloco(No *bloco, int reaproveitaEscopo) {
    int criouEscopo = bloco->filho1 != NULL && !reaproveitaEscopo;
    int reservado;
    No *comando;
    if (criouEscopo) {
        empilhaEscopo();
    }
    reservado = reservaDeclaracoes(bloco->filho1);
    for (comando = bloco->filho2; comando != NULL; comando = comando->proximo) {
        geraComando(comando);
    }
    if (reservado > 0) {
        somaConstante("$sp", "$sp", reservado);
        bytesLocais -= reservado;
    }
    if (criouEscopo) {
        removeEscopo();
    }
}

static void geraFuncao(No *funcao) {
    No *parametro;
    Simbolo *simbolo;
    int quantidade = 0;
    int posicao = 1;
    for (parametro = funcao->filho1; parametro != NULL; parametro = parametro->proximo) {
        quantidade++;
    }
    nomeFuncaoAtual = funcao->lexema;
    bytesLocais = 0;
    emite("f_%s:", funcao->lexema);
    emite("  addiu $sp, $sp, -8");
    emite("  sw $ra, 4($sp)");
    emite("  sw $fp, 0($sp)");
    emite("  move $fp, $sp");
    empilhaEscopo();
    for (parametro = funcao->filho1; parametro != NULL; parametro = parametro->proximo) {
        simbolo = insereParametro(parametro->lexema, parametro->tipo, posicao);
        simbolo->deslocamento = 8 + 4 * (quantidade - posicao);
        posicao++;
    }
    geraBloco(funcao->filho2, 1);
    removeEscopo();
    emite("  li $v0, 0");
    emite("r_%s:", funcao->lexema);
    emite("  move $sp, $fp");
    emite("  lw $fp, 0($sp)");
    emite("  lw $ra, 4($sp)");
    emite("  addiu $sp, $sp, 8");
    emite("  jr $ra");
}

static void geraGlobais(No *declaracoes) {
    No *declaracao;
    int posicao = 1;
    for (declaracao = declaracoes; declaracao != NULL; declaracao = declaracao->proximo) {
        insereVariavel(declaracao->lexema, declaracao->tipo, posicao);
        if (ehVetor(declaracao->tipo)) {
            emite("d_%s: .space %d", declaracao->lexema, 4 * declaracao->valor);
            emite("g_%s: .word d_%s", declaracao->lexema, declaracao->lexema);
        } else {
            emite("g_%s: .word 0", declaracao->lexema);
        }
        posicao++;
    }
}

static void geraCadeias(No *no) {
    while (no != NULL) {
        if (no->especie == NO_ESCREVA_CADEIA) {
            no->valor = contadorCadeias++;
            emite("s_%d: .asciiz %s", no->valor, no->lexema);
        }
        geraCadeias(no->filho1);
        geraCadeias(no->filho2);
        geraCadeias(no->filho3);
        no = no->proximo;
    }
}

void geraCodigo(No *programa, FILE *arquivo) {
    No *funcao;
    saida = arquivo;
    bytesLocais = 0;
    contadorRotulos = 0;
    contadorCadeias = 0;
    nomeFuncaoAtual = NULL;
    iniciaPilha();
    empilhaEscopo();
    emite(".data");
    geraGlobais(programa->filho1);
    geraCadeias(programa);
    emite(".text");
    emite(".globl main");
    emite("main:");
    emite("  move $fp, $sp");
    geraBloco(programa->filho3, 0);
    emite("  li $v0, 10");
    emite("  syscall");
    for (funcao = programa->filho2; funcao != NULL; funcao = funcao->proximo) {
        geraFuncao(funcao);
    }
    eliminaPilha();
}
