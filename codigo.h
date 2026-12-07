/*
 * codigo.h - Interface do gerador de codigo do G-V2.
 *
 * geraCodigo recebe a raiz da arvore sintatica abstrata de um programa
 * semanticamente correto e escreve, no arquivo indicado, o programa
 * equivalente em linguagem de montagem MIPS, pronto para ser executado no
 * SPIM ou no MARS.
 */
#ifndef CODIGO_H
#define CODIGO_H

#include <stdio.h>
#include "ast.h"

void geraCodigo(No *programa, FILE *arquivo);

#endif
