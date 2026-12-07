principal
[ i, soma : int; v[5] : int; nome[4] : car; outro[3] : int; ]
{
  i = 0;
  enquanto (i < 5) {
    v[i] = i * i;
    i = i + 1;
  }
  soma = 0;
  i = 0;
  enquanto (i < 5) {
    soma = soma + v[i];
    escreva v[i]; escreva ' ';
    i = i + 1;
  }
  novalinha;
  escreva soma; novalinha;
  nome[0] = 'G'; nome[1] = '-'; nome[2] = 'V'; nome[3] = '2';
  i = 0;
  enquanto (i < 4) { escreva nome[i]; i = i + 1; }
  novalinha;
  outro[0] = 1; outro[1] = 2; outro[2] = 3;
  v[outro[1]] = v[outro[0] + 2] + outro[2] * 10;
  escreva v[2]; novalinha;
  escreva v[4] - v[3]; novalinha;
  [ v[2] : int; k : int; ]
  {
    v[0] = 70; v[1] = 80; k = 1;
    escreva v[k] + v[0]; novalinha;
  }
  escreva v[0] + v[1]; novalinha;
}
