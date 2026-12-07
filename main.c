/*
 * main.c - Programa principal do compilador G-V2.
 *
 * Uso: ./g-v2 arquivo.g [-ast]
 *
 * Etapas da compilacao:
 *   1. Abre o arquivo fonte e o entrega ao analisador lexico pela variavel
 *      yyin, definida no codigo gerado pelo Flex.
 *   2. Chama yyparse(), o analisador sintatico gerado pelo Bison. Ele pede
 *      os tokens a yylex() e monta a arvore sintatica abstrata, deixando-a
 *      na variavel raiz. Erros lexicos e sintaticos sao reportados nessa
 *      etapa e encerram a compilacao.
 *   3. Se a opcao -ast foi passada, imprime a arvore.
 *   4. Chama o analisador semantico, que encerra a compilacao se encontrar
 *      erro.
 *   5. Chama o gerador de codigo, que escreve o programa MIPS em um
 *      arquivo com o mesmo nome do fonte e extensao .asm.
 *   6. Libera a memoria da arvore.
 *
 * montaNomeSaida troca a extensao do nome do arquivo fonte por .asm, ou
 * acrescenta .asm quando o nome nao tem extensao.
 *
 * O programa devolve 0 quando a compilacao termina sem erros e 1 em caso
 * de erro.
 */
#include <stdio.h>
#include <string.h>
#include "ast.h"
#include "semantico.h"
#include "codigo.h"

extern FILE *yyin;
extern int yyparse(void);

static void montaNomeSaida(const char *entrada, char *nomeSaida, size_t tamanho) {
    char *ponto;
    char *barra;
    snprintf(nomeSaida, tamanho - 4, "%s", entrada);
    ponto = strrchr(nomeSaida, '.');
    barra = strrchr(nomeSaida, '/');
    if (ponto != NULL && (barra == NULL || ponto > barra)) {
        *ponto = '\0';
    }
    strcat(nomeSaida, ".asm");
}

int main(int argc, char **argv) {
    char nomeSaida[1024];
    FILE *arquivoSaida;
    int resultado;
    if (argc < 2) {
        printf("uso: %s arquivo.g [-ast]\n", argv[0]);
        return 1;
    }
    yyin = fopen(argv[1], "r");
    if (yyin == NULL) {
        printf("ERRO: nao foi possivel abrir o arquivo %s\n", argv[1]);
        return 1;
    }
    resultado = yyparse();
    fclose(yyin);
    if (resultado != 0) {
        return 1;
    }
    if (argc > 2 && strcmp(argv[2], "-ast") == 0) {
        imprimeArvore(raiz, 0);
    }
    analisaSemantica(raiz);
    montaNomeSaida(argv[1], nomeSaida, sizeof(nomeSaida));
    arquivoSaida = fopen(nomeSaida, "w");
    if (arquivoSaida == NULL) {
        printf("ERRO: nao foi possivel criar o arquivo %s\n", nomeSaida);
        return 1;
    }
    geraCodigo(raiz, arquivoSaida);
    fclose(arquivoSaida);
    liberaArvore(raiz);
    printf("Compilacao concluida. Codigo gerado em %s\n", nomeSaida);
    return 0;
}
