global [ x : int; y : int; ]
funcao [
  f(x : int) : int
  [ z : int; ]
  {
    z = x * 2;
    [ x : int; ]
    {
      x = 1000;
      z = z + x;
    }
    retorne z + x;
  }
  g() : int
  {
    x = x + 1;
    retorne x + y;
  }
  h(y : int) : int
  {
    [ y : int; ]
    {
      y = 5;
      {
        [ y : int; ] { y = 9; retorne y + x; }
      }
    }
    retorne 0;
  }
]
principal
[ y : int; ]
{
  x = 10;
  y = 3;
  escreva f(4); novalinha;
  escreva g(); novalinha;
  escreva x; novalinha;
  [ x : int; ]
  {
    x = 77;
    escreva x + y; novalinha;
  }
  escreva x; novalinha;
  escreva h(1); novalinha;
  escreva y; novalinha;
}
