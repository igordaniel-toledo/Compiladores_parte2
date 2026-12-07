funcao [
  f(a : int) : int
  [ interna : int; ]
  {
    interna = a;
    retorne interna;
  }
]
principal
{
  escreva f(1);
  escreva interna;
}
