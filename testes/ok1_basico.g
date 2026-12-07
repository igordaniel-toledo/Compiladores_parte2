principal
[ x, y : int; c : car; ]
{
  x = 10;
  y = x + 2 * 3;
  escreva y; novalinha;
  se (x > y) entao escreva "maior"; senao escreva "menor"; fimse
  novalinha;
  enquanto (x < 14) { x = x + 1; escreva x; escreva ' '; }
  novalinha;
  c = 'a'; escreva c; novalinha;
  [ x : int; ] { x = 99; escreva x; novalinha; }
  escreva x; novalinha;
  escreva (7 - 2 - 1) * 3; novalinha;
  escreva -x + 20; novalinha;
  escreva (x == 14) & (y != 3); novalinha;
  escreva (x >= 15) || (y <= 16); novalinha;
  escreva !x; novalinha;
  escreva 20 / 3; novalinha;
  x = y = 7;
  escreva x + y; novalinha;
  /* comentario
     de varias linhas */
  se (c == 'a') entao escreva "igual"; fimse
  novalinha;
}
