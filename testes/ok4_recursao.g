funcao [
  fatorial(n : int) : int
  {
    se (n <= 1) entao retorne 1; fimse
    retorne n * fatorial(n - 1);
  }
  fibonacci(n : int) : int
  {
    se (n < 2) entao retorne n; fimse
    retorne fibonacci(n - 1) + fibonacci(n - 2);
  }
  mdc(a : int, b : int) : int
  {
    se (b == 0) entao retorne a; fimse
    retorne mdc(b, a - (a / b) * b);
  }
  potencia(base : int, expoente : int) : int
  {
    se (expoente == 0) entao retorne 1; fimse
    retorne base * potencia(base, expoente - 1);
  }
]
principal
[ i : int; ]
{
  escreva fatorial(5); novalinha;
  escreva fatorial(10); novalinha;
  i = 0;
  enquanto (i < 10) {
    escreva fibonacci(i); escreva ' ';
    i = i + 1;
  }
  novalinha;
  escreva mdc(48, 36); novalinha;
  escreva potencia(2, 10); novalinha;
}
