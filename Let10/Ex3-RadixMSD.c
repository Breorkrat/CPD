#include <stdio.h>
#include <stdlib.h>

void radixSortMSD(int*, int, int);
void countingSort(int*, int, int);
void printArray(int*, int);
int maiorNumero(int*, int);
int encontraMaiorOrdem(int*, int);


int main(){
  int entrada[] = {67,8,86,75,81};


  int tam = sizeof(entrada) / sizeof(entrada[0]);
  int ord = encontraMaiorOrdem(entrada, tam);

  radixSortMSD(entrada, ord, tam);

  printArray(entrada, tam);
  return 0;
}

void printArray(int* array, int n){
  for(int i = 0; i < n; i++)
    printf("%d ", array[i]);

  printf("\n");
}


/*
RADIX-SORT-MSD(A, d):
    # A é o vetor de entrada
    # d é a posição do dígito mais significativo
    se tamanho(A) <= 1 ou d <= 0:
        retornar A

    criar 10 listas (baldes) B[0..9]

    para cada elemento x em A:
        digito = obterDigito(x, d)
        inserir x em B[digito]

    para i de 0 até 9:
        B[i] = RADIX-SORT-MSD(B[i], d-1)

    concatenar B[0], B[1], ..., B[9]
    retornar A
*/

int eleva(int a, int b){
  int saida = 1;
  for (int i = 0; i < b; i++){
    saida *= a;
  }
  return saida;
}

void push(int numero, int* stack, int balde, int* sp){
  // Calcula se o número vai no stack crescente ou decrescente
  balde %= 2; // Se par, usa o stack de baixo, se ímpar, o de cima
  // Se ímpar
  if (balde) {
    stack[sp[1]] = numero;
    sp[1]--;
  }
  // Se par
  else {
    stack[sp[0]] = numero;
    sp[0]++;
  }
  return;
}


// t é o tipo de array, decrescente ou crescente, já que os stacks podem ser guardados de cima para baixo
void radixSortMSD_aux(int* A, int d, int n, int start, int tipo){
  if (n <= 1 || d < 0) return;

  // Fiquei um tempo pensando sobre e acredito que uma boa maneira de utilizar o espaço para baldes mas ainda garantindo que sempre tenha espaço dispoível
  // É criando baldes do tamanho da lista, já que assim mesmo que a lista seja inteiramente de 1 dígito, o balde desse dígito tem espaço suficiente.
  // Isso criaria um problema, já que teria 10 baldes de N posições, o que gasta bastante memória comparado à quantidade de dados.
  // A maneira que eu cheguei para reduzir esse problema é criando 5 listas com n posições, e usando cada lista para dois elementos, como um stack, que
  // para um dígito cresce de 0->n, e o outro cresce de n->0. Assim, a quantidade de memória é reduzida pela metade e ainda se pode utilizar arrays para ordenação
  int stacks[5][n];

  int tamStacks = 5*n;

  // Limpa stacks
  for (int i = 0; i < tamStacks; i++) stacks[0][i] = 0;

  int t = n-1; // Topo do stack
  int sp[5][2] =  {0, t, 0, t, 0, t, 0, t, 0, t}; // Stack pointers de cada balde
  //          ^^   0, 1, 2, 3, 4, 5, 6, 7, 8, 9

  if (tipo == 1){
    for (int i = 0; i < n; i++){
      int div = eleva(10, d);
      int digito = (A[i]/div)%10;
      push(A[i], stacks[digito/2], digito, sp[digito/2]); // Cada stack possui 2 dígitos, por isso o push é em digito/2
    }
  } else {
    for (int i = start; i > start-n; i--){
      int div = eleva(10, d);
      int digito = (A[i]/div)%10;
      push(A[i], stacks[digito/2], digito, sp[digito/2]); // Cada stack possui 2 dígitos, por isso o push é em digito/2
    }
  }

  for (int i = 0; i < 10; i++){
    if (i%2 == 0) radixSortMSD_aux(stacks[i/2], d-1, sp[i/2][i%2], 0, 1);
    else          radixSortMSD_aux(stacks[i/2], d-1, t - sp[i/2][i%2], t, -1);
  }


  int indexA;
  if (tipo == 1) indexA = start;
  else indexA = start - n + 1;

  for (int i = 0; i < 5; i++){  // Passa por cada stack
    for (int j = 0; j < sp[i][0]; j++) {
      A[indexA] = stacks[i][j];  // Passa pelo stack i de baixo até sp[0];
      indexA++;
    }
    for (int j = sp[i][1] + 1; j < n; j++){
      A[indexA] = stacks[i][j];  // Passa pelo stack i de cima até sp[1];
      indexA++;
    }
  }
}

// Encontra ordem do número, ou seja, quantos dígitos ele tem
int encontraMaiorOrdem(int* arr, int tam){
  int maior = arr[0];
  int ord = 0;
  for (int i = 1; i < tam; i++){
    if (arr[i] > maior) maior = arr[i];
  }

  while (maior >= 10){
    maior /= 10;
    ord++;
  }

  return ord;
}
void radixSortMSD(int* A, int d, int n){
  radixSortMSD_aux(A, d, n, 0, 1);
}
