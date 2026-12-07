# Makefile do compilador G-V2.
#
# make        gera o executavel g-v2
# make teste  roda todos os testes (precisa do spim instalado)
# make clean  apaga tudo o que foi gerado
#
# Passos da construcao:
#   1. O Bison le g-v2.y e gera g-v2.tab.c (o analisador sintatico) e
#      g-v2.tab.h (os codigos dos tokens, usados pelo analisador lexico).
#   2. O Flex le g-v2.l e gera lex.yy.c (o analisador lexico). Ele depende
#      de g-v2.tab.h, por isso o Bison roda antes.
#   3. Cada arquivo .c, gerado ou escrito a mao, e compilado para um .o.
#   4. Os arquivos .o sao ligados no executavel g-v2.
#
# Modulos: ast (arvore sintatica abstrata), tabela (pilha de tabelas de
# simbolos), semantico (analisador semantico), codigo (gerador de codigo
# MIPS) e main (programa principal).

CC = gcc
CFLAGS = -Wall -g

OBJETOS = g-v2.tab.o lex.yy.o ast.o tabela.o semantico.o codigo.o main.o

all: g-v2

g-v2: $(OBJETOS)
	$(CC) $(CFLAGS) -o g-v2 $(OBJETOS)

g-v2.tab.c g-v2.tab.h: g-v2.y
	bison -d g-v2.y

lex.yy.c: g-v2.l g-v2.tab.h
	flex g-v2.l

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

g-v2.tab.o lex.yy.o ast.o tabela.o semantico.o codigo.o main.o: ast.h
lex.yy.o: g-v2.tab.h
tabela.o semantico.o codigo.o: tabela.h
semantico.o main.o: semantico.h
codigo.o main.o: codigo.h

teste: g-v2
	./roda_testes.sh

clean:
	rm -f g-v2 *.o g-v2.tab.c g-v2.tab.h g-v2.output lex.yy.c testes/*.asm
