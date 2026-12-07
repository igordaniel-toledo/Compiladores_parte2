funcao [
  soma(a : int, b : int) : int
  {
    retorne a + b;
  }
  subtrai(a : int, b : int) : int
  {
    retorne a - b;
  }
  dobro(n : int) : int
  [ r : int; ]
  {
    r = soma(n, n);
    retorne r;
  }
  sete() : int
  {
    retorne 7;
  }
  maior(a : int, b : int) : int
  {
    se (a > b) entao retorne a; fimse
    retorne b;
  }
  ehVogal(c : car) : int
  {
    se (c == 'a') entao retorne 1; fimse
    se (c == 'e') entao retorne 1; fimse
    se (c == 'i') entao retorne 1; fimse
    se (c == 'o') entao retorne 1; fimse
    se (c == 'u') entao retorne 1; fimse
    retorne 0;
  }
  tres(a : int, b : int, c : int) : int
  {
    retorne a * 100 + b * 10 + c;
  }
]
principal
[ x : int; ]
{
  escreva soma(2, 3); novalinha;
  escreva subtrai(10, 4); novalinha;
  escreva dobro(21); novalinha;
  escreva sete(); novalinha;
  escreva maior(3, 9); novalinha;
  escreva maior(9, 3); novalinha;
  x = soma(1, 2) + dobro(5) * 2;
  escreva x; novalinha;
  escreva soma(soma(1, 2), subtrai(10, sete())); novalinha;
  escreva ehVogal('e'); escreva ehVogal('z'); novalinha;
  escreva tres(1, 2, 3); novalinha;
  escreva 1000 - tres(sete(), soma(1, 1), 4); novalinha;
}
