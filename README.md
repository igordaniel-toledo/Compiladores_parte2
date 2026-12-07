# Compilador G-V2

Compilador didático da linguagem G-V2 para assembly MIPS (SPIM ou MARS).
Trabalho 2 de Compiladores, INF/UFG.

## Como usar

Requisitos: `gcc`, `make`, `flex`, `bison` e, para executar o código gerado, `spim`.

```bash
make                          # gera o executável g-v2
./g-v2 programa.g             # gera programa.asm
./g-v2 programa.g -ast        # também imprime a árvore sintática abstrata
spim -file programa.asm       # executa o código gerado
make teste                    # roda os 44 testes e compara com a saída esperada
make clean                    # apaga o que foi gerado
```

## Exemplo

```
global [ total : int; ]
funcao [
  soma(v[] : int, n : int) : int
  [ i, s : int; ]
  {
    i = 0; s = 0;
    enquanto (i < n) { s = s + v[i]; i = i + 1; }
    retorne s;
  }
]
principal
[ dados[3] : int; ]
{
  dados[0] = 10; dados[1] = 20; dados[2] = 30;
  total = soma(dados, 3);
  escreva "total = "; escreva total; novalinha;
}
```

Saída ao executar: `total = 60`

## Arquivos

| Arquivo | Conteúdo |
| --- | --- |
| `g-v2.l` | Analisador léxico (Flex) |
| `g-v2.y` | Gramática e ações que montam a AST (Bison) |
| `ast.h`, `ast.c` | Nós da árvore sintática abstrata |
| `tabela.h`, `tabela.c` | Pilha de tabelas de símbolos |
| `semantico.h`, `semantico.c` | Analisador semântico |
| `codigo.h`, `codigo.c` | Gerador de código MIPS |
| `main.c` | Programa principal |
| `Makefile` | Construção do executável |
| `roda_testes.sh` | Executa os testes e compara com `testes/esperado` |
| `testes/` | 10 programas corretos e 34 programas com erro |

Cada arquivo começa com um comentário que explica o que ele faz e como funciona.

## Decisões de projeto

| Assunto | Decisão |
| --- | --- |
| Tipos | Quatro tipos: int, car, vetor de int e vetor de car |
| Vetor | Um ponteiro mais a área de dados; `v[i]` funciona igual para vetor local, global e parâmetro |
| Passagem de vetor | Por referência: o argumento é o endereço do primeiro elemento |
| Atribuição entre vetores | Copia o endereço, só entre vetores do mesmo tipo básico |
| Tamanho dos dados | 4 bytes para int, car e cada elemento de vetor |
| Parâmetros | Ficam no mesmo escopo das variáveis do bloco externo da função |
| Funções | Só podem ser chamadas depois de declaradas; recursão é permitida |
| `retorne` no principal | Erro semântico |
| Função sem `retorne` | Permitido; devolve 0 |
| Operadores lógicos | Avaliam sempre os dois operandos |
| INTCONST | Sem sinal no léxico; o `-` é tratado pela gramática, para `a-1` funcionar |
| Condição de `se` e `enquanto` | Aceita int ou car; zero é falso |

## Mensagens de erro

A compilação termina no primeiro erro, e nenhum `.asm` é gerado.

| Fase | Formato |
| --- | --- |
| Léxico | `ERRO: CARACTERE INVÁLIDO <linha>`, `ERRO: COMENTÁRIO NAO TERMINA <linha>`, `ERRO: CADEIA DE CARACTERES OCUPA MAIS DE UMA LINHA <linha>` |
| Sintático | `ERRO: erro sintatico proximo de '<token>' na linha <linha>` |
| Semântico | `ERRO: <mensagem> na linha <linha>` |

## Limites do SPIM

O SPIM começa com 64 KB de dados e limita o tamanho da pilha. Vetores
globais que somem mais de uns 16000 elementos, ou vetores locais muito
grandes, precisam de mais memória no simulador:

```bash
spim -sdata 2000000 -lstack 2000000 -file programa.asm
```
