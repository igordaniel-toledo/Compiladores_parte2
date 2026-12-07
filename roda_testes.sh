#!/bin/bash
# roda_testes.sh - Executa todos os testes do compilador G-V2.
#
# Uso: ./roda_testes.sh   (ou make teste)
#
# Para cada arquivo testes/*.g:
#   - se o nome comeca com "ok", o programa e compilado, o codigo MIPS
#     gerado e executado no SPIM e a saida da execucao e comparada com
#     testes/esperado/NOME.txt. Se existir testes/entrada/NOME.txt, esse
#     arquivo e usado como entrada do programa (comando leia);
#   - se o nome comeca com "erro", o programa nao deve compilar, e a
#     mensagem impressa pelo compilador e comparada com
#     testes/esperado/NOME.txt.
#
# As linhas iniciais que o SPIM imprime ao carregar (ate a linha
# "Loaded:") sao descartadas antes da comparacao.
#
# Ao final sao mostrados os totais de testes aprovados e reprovados. O
# script devolve 0 se todos passaram e 1 caso contrario.

aprovados=0
reprovados=0

for fonte in testes/*.g; do
    nome=$(basename "$fonte" .g)
    esperado=$(cat "testes/esperado/$nome.txt" 2>/dev/null)
    if [[ "$nome" == ok* ]]; then
        entrada="testes/entrada/$nome.txt"
        if [ ! -f "$entrada" ]; then
            entrada=/dev/null
        fi
        ./g-v2 "$fonte" > /dev/null
        obtido=$(spim -file "testes/$nome.asm" < "$entrada" 2>&1 | sed '1,/^Loaded:/d')
    else
        obtido=$(./g-v2 "$fonte" 2>&1)
    fi
    if [ "$obtido" == "$esperado" ]; then
        echo "aprovado   $nome"
        aprovados=$((aprovados + 1))
    else
        echo "REPROVADO  $nome"
        echo "  esperado: $esperado"
        echo "  obtido:   $obtido"
        reprovados=$((reprovados + 1))
    fi
done

echo
echo "aprovados: $aprovados   reprovados: $reprovados"
[ "$reprovados" -eq 0 ]
