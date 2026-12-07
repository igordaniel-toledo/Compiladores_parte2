global [ dados[6] : int; ]
funcao [
  preenche(v[] : int, n : int) : int
  [ i : int; ]
  {
    i = 0;
    enquanto (i < n) {
      v[i] = (n - i) * 3;
      i = i + 1;
    }
    retorne n;
  }
  somaVetor(v[] : int, n : int) : int
  [ i, s : int; ]
  {
    i = 0; s = 0;
    enquanto (i < n) { s = s + v[i]; i = i + 1; }
    retorne s;
  }
  ordena(v[] : int, n : int) : int
  [ i, j, aux, trocas : int; ]
  {
    trocas = 0;
    i = 0;
    enquanto (i < n - 1) {
      j = 0;
      enquanto (j < n - 1 - i) {
        se (v[j] > v[j + 1]) entao
          { aux = v[j]; v[j] = v[j + 1]; v[j + 1] = aux; trocas = trocas + 1; }
        fimse
        j = j + 1;
      }
      i = i + 1;
    }
    retorne trocas;
  }
  mostra(v[] : int, n : int) : int
  [ i : int; ]
  {
    i = 0;
    enquanto (i < n) { escreva v[i]; escreva ' '; i = i + 1; }
    novalinha;
    retorne 0;
  }
  repassa(v[] : int, n : int) : int
  {
    retorne somaVetor(v, n);
  }
  maiuscula(texto[] : car, n : int) : int
  [ i : int; ]
  {
    i = 0;
    enquanto (i < n) {
      se (texto[i] == 'a') entao texto[i] = 'A'; fimse
      i = i + 1;
    }
    retorne 0;
  }
]
principal
[ local[4] : int; apelido[4] : int; palavra[4] : car; r, i : int; ]
{
  r = preenche(dados, 6);
  r = mostra(dados, 6);
  escreva somaVetor(dados, 6); novalinha;
  escreva ordena(dados, 6); novalinha;
  r = mostra(dados, 6);
  r = preenche(local, 4);
  r = mostra(local, 4);
  escreva repassa(local, 4); novalinha;
  apelido = local;
  apelido[0] = 500;
  escreva local[0]; novalinha;
  palavra[0] = 'c'; palavra[1] = 'a'; palavra[2] = 's'; palavra[3] = 'a';
  r = maiuscula(palavra, 4);
  i = 0;
  enquanto (i < 4) { escreva palavra[i]; i = i + 1; }
  novalinha;
  escreva somaVetor(dados, 3) + local[1]; novalinha;
}
