funcao [
  media(v[] : int, n : int) : int
  [ i, s : int; ]
  {
    i = 0; s = 0;
    enquanto (i < n) { s = s + v[i]; i = i + 1; }
    retorne s / n;
  }
]
principal
[ n, i : int; notas[10] : int; ]
{
  escreva "quantidade: ";
  leia n;
  i = 0;
  enquanto (i < n) {
    leia notas[i];
    i = i + 1;
  }
  escreva "media = "; escreva media(notas, n); novalinha;
}
