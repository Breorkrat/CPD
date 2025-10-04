#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// -------------------------
// COUNTING SORT
// -------------------------
void counting_sort(int* A, int k, int n){
  int acumulador[k+1];
  for (int i = 0; i <= k; i++) acumulador[i] = 0;
  int final[n];

  // Contagem
  for (int i = 0; i < n; i++){
    acumulador[A[i]]++;
  }

  // Contagem cumulativa
  for (int i = 1; i <= k; i++){
    acumulador[i] += acumulador[i-1];
  }

  // Saída
  for (int i = n-1; i >= 0; i--){
    final[acumulador[A[i]] - 1] = A[i];
    acumulador[A[i]]--;
  }
  for (int i = 0; i < n; i++) A[i] = final[i];

} 
// -------------------------
// RADIX SORT (LSD)
// -------------------------
void counting_sort_lsd(int* vetor, int magnitude, int n){
  int acumulador[10] = { 0 };
  int resultado[n]; 

  // Contagem
  for (int i = 0; i < n; i++){
    acumulador[vetor[i] / magnitude % 10]++;
  }

  // Contagem cumulativa
  for (int i = 1; i < 10; i++){
    acumulador[i] += acumulador[i-1];
  }

  // Constrói vetor ordenado
  for (int i = n-1; i >= 0; i--){
    resultado[acumulador[(vetor[i] / magnitude) % 10] - 1] = vetor[i];
    acumulador[(vetor[i] / magnitude) % 10]--;
  }

  // Copia resultado para vetor de entrada
  for (int i = 0; i < n; i++) vetor[i] = resultado[i];
} 
int maiorNumero(int* arr, int tam){
  int n = arr[0];
  for (int i = 0; i < tam; i++) if (arr[i] > n) n == arr[i];
  return n;
}
void radix_sort_lsd(int* A, int d){
  int max = maiorNumero(A, d);

  // Faz enquanto o maior número dividido pela magnitude for maior que zero, ou seja, tem um digito a mais que ainda não foi contado.
  for (int mag = 1; max / mag > 0; mag *= 10){
    counting_sort_lsd(A, mag, d);
  }
}
// -------------------------
// RADIX SORT (MSD)
// -------------------------
// Encontra ordem do maior elemento do array, ou seja, quantos dígitos ele tem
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
// Fiquei um tempo pensando sobre e acredito que uma boa maneira de utilizar o espaço para baldes mas ainda garantindo que sempre tenha espaço dispoível
// É criando baldes do tamanho da lista, já que assim mesmo que a lista seja inteiramente de 1 dígito, o balde desse dígito tem espaço suficiente.
// Isso criaria um problema, já que teria 10 baldes de N posições, o que gasta bastante memória comparado à quantidade de dados.
// A maneira que eu cheguei para reduzir esse problema é criando 5 listas com n posições, e usando cada lista para dois elementos, como um stack, que
// para um dígito cresce de 0->n, e o outro cresce de n->0. Assim, a quantidade de memória é reduzida pela metade e ainda se pode utilizar arrays para ordenação

// t é o tipo de array, crescente(1) ou decrescente(-1), já que os stacks podem ser guardados de cima para baixo
void radix_sort_msd_aux(int* A, int d, int n, int start, int tipo){
  if (n <= 1 || d < 0) return;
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
    if (i%2 == 0) radix_sort_msd_aux(stacks[i/2], d-1, sp[i/2][i%2], 0, 1);
    else          radix_sort_msd_aux(stacks[i/2], d-1, t - sp[i/2][i%2], t, -1);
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
      A[indexA] = stacks[i][j];  // Passa pelo stack i de sp[1] até o topo;
      indexA++;
    }
  }
}
void radix_sort_msd(int* A, int d, int n){
  radix_sort_msd_aux(A, d, n, 0, 1);
}

void printArray(int* array, int n){
  for(int i = 0; i < n; i++)
    printf("%d ", array[i]);

  printf("\n");
}

int main() {
    srand(time(NULL));

    int n1 = 1000, n2 = 10000;
    int *vetor1 = (int*) malloc(n1 * sizeof(int));
    int *vetor2 = (int*) malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        vetor1[i] = rand() % 100000;
    for (int i = 0; i < n2; i++)
        vetor2[i] = rand() % 100000;

    /*void (*algoritmos[3])(int*, int) = {counting_sort, radix_sort_lsd, radix_sort_msd};
    char *nomes[3] = {"Counting Sort", "Radix Sort LSD", "Radix Sort MSD"};

    for (int a = 0; a < 3; a++) {
        for (int i = 0; i < 2; i++) {
            int n = (i == 0 ? n1 : n2);
            int *copia = (int*) malloc(n * sizeof(int));
            for (int j = 0; j < n; j++)
                copia[j] = (i == 0 ? vetor1[j] : vetor2[j]);

            clock_t inicio = clock();
            algoritmos[a](copia, n);
            clock_t fim = clock();

            double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
            printf("%s - Vetor %d (%d elementos): %.4f segundos\n",
                   nomes[a], i + 1, n, tempo);

            free(copia);
        }
    }*/
      // Counting
      for (int i = 0; i < 2; i++) {
          int n = (i == 0 ? n1 : n2);
          int *copia = (int*) malloc(n * sizeof(int));
          for (int j = 0; j < n; j++)
              copia[j] = (i == 0 ? vetor1[j] : vetor2[j]);

          clock_t inicio = clock();
          counting_sort(copia, 99999, n);
          clock_t fim = clock();

          double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
          //printArray(copia, n);
          printf("Counting Sort - Vetor %d (%d elementos): %.4f segundos\n",
                  i + 1, n, tempo);

          free(copia);
      }
      // Radix LSD
      for (int i = 0; i < 2; i++) {
          int n = (i == 0 ? n1 : n2);
          int *copia = (int*) malloc(n * sizeof(int));
          for (int j = 0; j < n; j++)
              copia[j] = (i == 0 ? vetor1[j] : vetor2[j]);

          clock_t inicio = clock();
          radix_sort_lsd(copia, n);
          clock_t fim = clock();

          double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
          //printArray(copia, n);
          printf("Radix Sort LSD - Vetor %d (%d elementos): %.4f segundos\n",
                   i + 1, n, tempo);

          free(copia);
      }
      // Radix MSD
      for (int i = 0; i < 2; i++) {
          int n = (i == 0 ? n1 : n2);
          int *copia = (int*) malloc(n * sizeof(int));
          for (int j = 0; j < n; j++)
              copia[j] = (i == 0 ? vetor1[j] : vetor2[j]);

          int ord = encontraMaiorOrdem(copia, n);
          clock_t inicio = clock();
          radix_sort_msd(copia, ord, n);
          clock_t fim = clock();

          double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;
          //printArray(copia, n);
          printf("Radix Sort MSD - Vetor %d (%d elementos): %.4f segundos\n",
                  i + 1, n, tempo);

          free(copia);
      }

    free(vetor1);
    free(vetor2);
    return 0;
}
