global [ total, contador : int; letra : car; ]
funcao [
  acumula(valor : int) : int
  {
    total = total + valor;
    contador = contador + 1;
    retorne total;
  }
  proximaLetra() : car
  {
    letra = 'b';
    retorne letra;
  }
]
principal
[ r : int; c : car; ]
{
  total = 0;
  contador = 0;
  letra = 'a';
  r = acumula(5);
  r = acumula(10);
  r = acumula(20);
  escreva "total = "; escreva total; novalinha;
  escreva "contador = "; escreva contador; novalinha;
  escreva "retorno = "; escreva r; novalinha;
  escreva letra;
  c = proximaLetra();
  escreva c;
  escreva letra;
  novalinha;
}
