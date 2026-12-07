global [ b, j, main : int; add[3] : car; tabela[4] : int; ]
funcao [
  semRetorno(a : int) : int
  {
    b = a;
  }
  procura(v[] : int, n : int, alvo : int) : int
  [ i : int; ]
  {
    i = 0;
    enquanto (i < n) {
      [ atual, copia[2] : int; ]
      {
        atual = v[i];
        copia[0] = atual; copia[1] = i;
        se (copia[0] == alvo) entao retorne copia[1]; fimse
      }
      i = i + 1;
    }
    retorne -1;
  }
  li(move : int) : int
  [ sw[2] : int; ]
  {
    sw[0] = move; sw[1] = move * 2;
    retorne sw[0] + sw[1];
  }
  troca(v[] : int, x : int, y : int) : int
  [ aux : int; ]
  {
    aux = v[x]; v[x] = v[y]; v[y] = aux;
    retorne v[x];
  }
  conta(texto[] : car, n : int, c : car) : int
  [ i, total : int; ]
  {
    i = 0; total = 0;
    enquanto (i < n) {
      se (texto[i] == c) entao total = total + 1; fimse
      i = i + 1;
    }
    retorne total;
  }
]
principal
[ i, x : int; c : car; ]
{
  b = 1; j = 2; main = 3;
  escreva b + j + main; novalinha;
  x = semRetorno(40);
  escreva b; escreva ' '; escreva x; novalinha;
  i = 0;
  enquanto (i < 4) { tabela[i] = i * 10 + 5; i = i + 1; }
  escreva procura(tabela, 4, 25); novalinha;
  escreva procura(tabela, 4, 99); novalinha;
  escreva li(7); novalinha;
  escreva troca(tabela, 0, procura(tabela, 4, 35)); novalinha;
  escreva tabela[0]; escreva ' '; escreva tabela[3]; novalinha;
  i = 0;
  x = tabela[i = i + 1] = 8;
  escreva x; escreva ' '; escreva i; escreva ' '; escreva tabela[1]; novalinha;
  add[0] = 'o'; add[1] = 'v'; add[2] = 'o';
  escreva conta(add, 3, 'o'); novalinha;
  escreva "tab\taqui"; novalinha;
  c = '\n';
  escreva 'x'; escreva c; escreva 'y'; novalinha;
  escreva -(3 + 4) * 2; novalinha;
  escreva !(1 > 2) & !0; novalinha;
  escreva 7 / 2 * 2 + 7 - 7 / 2 * 2; novalinha;
  se (c) entao escreva "car na condicao"; fimse
  novalinha;
  enquanto (0) ;
  ;
}
