/*
 * semantico.h - Interface do analisador semantico do G-V2.
 *
 * analisaSemantica recebe a raiz da arvore sintatica abstrata e percorre
 * a arvore inteira conferindo as regras de escopo e de tipos da linguagem.
 * Se encontrar um erro, imprime a mensagem com a linha e encerra a
 * compilacao. Se voltar, o programa esta semanticamente correto e todos os
 * nos de expressao estao anotados com o seu tipo.
 */
#ifndef SEMANTICO_H
#define SEMANTICO_H

#include "ast.h"

void analisaSemantica(No *programa);

#endif
