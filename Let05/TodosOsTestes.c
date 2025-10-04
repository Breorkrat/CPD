#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<math.h>
#include<stdbool.h>

#define N_ALGOs 6                                                               // Qtd de algoritmos a serem testados
#define QTD_ARRAYS 3                                                            // quantidade de arrays a serem processados (1 por tipo)
#define POTENCIAS 5                                                             // potências de 10 a serem testadas como tamanhos de arrays

struct log_info{
  int comparacoes;
  int trocas;
  double tempo;
  int tamanho;
  char sigla[5];
  char tipo;
};

struct algo_info{
  char name[15];
  char acronym[5];
  void (*function)(int*, int, struct log_info*);
};

struct array_info{
  char name[15];
  char type;
  int* contents;
};

// Tamanho do array de 's' para teste do exercício 3
#define SIZE 100000UL                                                          // Tamanho do array

void bubblesort(int*, int, struct log_info*);
void shakesort(int*, int, struct log_info*);
void combsort(int*, int, struct log_info*);
void quicksort(int*, int, struct log_info*);
void quicksort_aux(int*, int, int, struct log_info*);
int particiona(int*, int, int, struct log_info*);

// Quicksort 2: Quicksort melhorado para arrays crescentes.
void quicksort2(int*, int, struct log_info*);
void quicksort2_aux(int*, int, int, struct log_info*);
int particiona2(int*, int, int, struct log_info*);

// Quicksort 3: Quicksort melhorado para arrays crescentes e com verificação de elementos repetidos.
void quicksort3(int*, int, struct log_info*);
void quicksort3_aux(int*, int, int, struct log_info*);
int particiona3(int*, int, int, struct log_info*);

void testeExercício2();
void testeExercício3();

void swap(int *, int *);

int main(void){
  int info_total = N_ALGOs*3*(POTENCIAS-2);
  struct algo_info algoritmos[N_ALGOs];                                                // array de structs que armazenam as funções dos algoritmos a testar
  struct array_info arrays[3];                                                         // array de informações sobre arrays a serem processados
  struct log_info *results = malloc(sizeof(struct log_info)*info_total);                      // armazena resultados do processamento de um algoritmo em um array
  struct log_info log;                                                                 // armazena contadores de comparações e trocas, além do tempo
  int* tmp_array;
  clock_t t;
  int i, algo, arr, size, potencia, result;

  // inicializa array com informações sobre os algoritmos a serem testados
  strcpy(algoritmos[0].name, "Bubblesort");
  strcpy(algoritmos[0].acronym, "BBST");
  algoritmos[0].function = &bubblesort;

  strcpy(algoritmos[1].name, "Quicksort");
  strcpy(algoritmos[1].acronym, "QQST");
  algoritmos[1].function = &quicksort;

  strcpy(algoritmos[2].name, "Shakesort");
  strcpy(algoritmos[2].acronym, "SKST");
  algoritmos[2].function = &shakesort;

  strcpy(algoritmos[3].name, "Combsort");
  strcpy(algoritmos[3].acronym, "CBST");
  algoritmos[3].function = &combsort;

  strcpy(algoritmos[4].name, "Quicksort 2");
  strcpy(algoritmos[4].acronym, "QST2");
  algoritmos[4].function = &quicksort2;

  strcpy(algoritmos[5].name, "Quicksort 3");
  strcpy(algoritmos[5].acronym, "QST3");
  algoritmos[5].function = &quicksort3;

  srand(42);                                                                    // inicializa gerador de números aleatórios
  result = 0;

  // cria e inicializa arrays de diferentes tamanhos
  for(potencia=2;potencia<POTENCIAS;potencia++){
    size = (int)pow(10.0, (float)potencia);

    strcpy(arrays[0].name, "Crescente");
    arrays[0].type = 'C';
    arrays[0].contents = (int*) malloc(sizeof(int)*size);
    strcpy(arrays[1].name, "Decrescente");
    arrays[1].type = 'D';
    arrays[1].contents = (int*) malloc(sizeof(int)*size);
    strcpy(arrays[2].name, "Randômico");
    arrays[2].type = 'R';
    arrays[2].contents = (int*) malloc(sizeof(int)*size);

    for(i=0;i<size;i++){
      arrays[0].contents[i] = i+1;                                              // array decrescente
      arrays[1].contents[i] = size-i;                                           // array decrescente
      arrays[2].contents[i] = rand() % size;                                    // array aleatório
    }

    // testa algoritmos com os arrays
    tmp_array = (int*) malloc(sizeof(int)*size);
    for(arr=0;arr<QTD_ARRAYS;arr++){
      printf("Array %s de tamanho %d gerado: ", arrays[arr].name, size);
      for(i=0;i<size;i++) printf("%d ", arrays[arr].contents[i]);
      printf("\n");

      for(algo=0; algo<N_ALGOs; algo++){
        printf("\nOrdenando array por %s...\n", algoritmos[algo].name);
        memcpy(tmp_array, arrays[arr].contents, sizeof(int)*size);

        t = clock();
        algoritmos[algo].function(tmp_array, size, &results[result]);
        results[result].tempo = ((double)(clock()-t))/CLOCKS_PER_SEC;           // tempo decorrido (em segundos)

        printf("\nArray ordenado: ");
        for(i=0;i<size;i++) printf("%d ", tmp_array[i]);

        printf("\nQuantidade de trocas: %d", results[result].trocas);
        printf("\nQuantidade de comparações: %d", results[result].comparacoes);
        printf("\nTempo de processamento: %f segundos\n", results[result].tempo);

        strcpy(results[result].sigla, algoritmos[algo].acronym);
        results[result].tipo = arrays[arr].type;
        results[result].tamanho = size;
        result++;
      }
      printf("\n");
    }
    printf("\n");

    free(tmp_array);
    for(arr=0;i<QTD_ARRAYS;arr++) free(arrays[arr].contents);
  }


  printf("Algoritmo - Array -  Tamanho - Comparações -    Trocas   -  Tempo (s)\n");
  for(i=0;i<info_total;i++) printf("%9s - %5c - %8d - %11d - %11d - %10.7f\n", results[i].sigla, results[i].tipo, results[i].tamanho, results[i].comparacoes, results[i].trocas, results[i].tempo);

  // inclua aqui o código para salvar em arquivo (caso não use o Google colab)
  testeExercício2();
  testeExercício3();
  return 0;
}

// Exercício 2, com array de 1.000.000 elementos em ordem crescente
void testeExercício2(){
  struct log_info results;
  int* tmp_array;
  clock_t t;
  int i;

  // cria e inicializa array crescente
  tmp_array = (int*) malloc(sizeof(int)*SIZE);
  if(tmp_array!=NULL){
    for(i=0; i<SIZE; tmp_array[i++]=i);

    // testa algoritmo no array
    printf("\nOrdenando array por Quicksort 2...\n");
    t = clock();
    //quicksort(tmp_array, SIZE, &results);
    quicksort2(tmp_array, SIZE, &results);
    results.tempo = ((double)(clock()-t))/CLOCKS_PER_SEC;

    printf("\nArray ordenado: ");
    for(i=0;i<SIZE;i++) printf("%d ", tmp_array[i]);

    printf("\nQuantidade de trocas: %d", results.trocas);
    printf("\nQuantidade de comparações: %d", results.comparacoes);
    printf("\nTempo de processamento: %f segundos\n", results.tempo);

    free(tmp_array);
  }
}

// Exercício 3, com array de 1.000.000 de '1's: (teste apenas no quicksort 3 já que levaria muito tempo para testar nos outros não otimizados)
void testeExercício3(){
  struct log_info results;
  int* tmp_array;
  clock_t t;
  int i;

  tmp_array = (int*) malloc(sizeof(int)*SIZE);
  if(tmp_array!=NULL){
    for(i=0; i<SIZE; tmp_array[i++]=1);

    // testa algoritmo no array
    printf("\nOrdenando array por Quicksort 3...\n");
    t = clock();
    quicksort3(tmp_array, SIZE, &results);
    results.tempo = ((double)(clock()-t))/CLOCKS_PER_SEC;

    printf("\nArray ordenado: ");
    for(i=0;i<SIZE;i++) printf("%d ", tmp_array[i]);

    printf("\nQuantidade de trocas: %d", results.trocas);
    printf("\nQuantidade de comparações: %d", results.comparacoes);
    printf("\nTempo de processamento: %f segundos\n", results.tempo);

    free(tmp_array);
  }
}

// *****************************************************************************
// Funções de Ordenação

void bubblesort(int* array, int array_size, struct log_info* log){
    int trocas = 0;
    int comparacoes = 0;
    int pos_troca = 0;
    bool troca = true;
    int qtd_elementos = array_size-1;

    while(troca){
        troca = false;
        for(int i=0; i<qtd_elementos;i++){
            comparacoes = comparacoes + 1;
            if(array[i] > array[i+1]){
              swap(&array[i], &array[i+1]);
              troca = true;
              pos_troca = i;
              trocas = trocas + 1;
            }
        }
        qtd_elementos = pos_troca;
    }

    log->trocas = trocas;
    log->comparacoes = comparacoes;
}

void quicksort(int* array, int array_size, struct log_info* log){
  log->trocas = 0;
  log->comparacoes = 0;
  quicksort_aux(array, 0, array_size-1, log);
}

void quicksort_aux(int* array, int i, int f, struct log_info* log){
    int p;
    if(f>i){
		  p = particiona(array, i, f, log);
		  quicksort_aux(array, i, p-1, log);
		  quicksort_aux(array, p+1, f, log);
	}
}

int particiona(int* array, int esq, int dir, struct log_info* log){
  int i=esq+1, j=dir, pivo=esq;
  while(j>i){
    while(array[i]<array[pivo] && i<dir) {
      i++;
      log->comparacoes++;
    }
    while(array[j]>=array[pivo] && j>esq){
      j--;
      log->comparacoes++;
    }

    if(i<j && array[i]>array[j]){
      swap(&array[i], &array[j]);
      log->comparacoes++;
      log->trocas++;
    }
  }

  if(array[j]<array[pivo]){
	  swap(&array[pivo], &array[j]);
    log->comparacoes++;
    log->trocas++;
  }
  return j;
}

void swap(int *n1, int *n2){
	int troca = *n1;
	*n1 = *n2;
	*n2 = troca;
}

// *****************************************************************************
// Implementação dos seus algoritmos:

void shakesort(int* array, int array_size, struct log_info* log){
  int trocas = 0;
  int comparacoes = 0;

  // seu código aqui
  char trocou = 1;
  int inicio = 0;
  int fim = array_size;

  while(trocou){
    // "Bubblesort" para a direita
    trocou = 0;
    for (int i = inicio; i < fim; i++){
      if (array[i] > array[i+1]){
        swap(array+i, array+i+1);
        trocas++;
        trocou = 1;
      }
      comparacoes++;
    }

    // Se não houveram trocas, o array está ordenado
    if(!trocou) {
      log->trocas = trocas;
      log->comparacoes = comparacoes;
      return;
    }
    fim--;

    // "Bubblesort" para a esquerda
    trocou = 0;
    for (int i = fim; i > inicio; i--){
      if (array[i] < array[i-1]){
        swap(array+i, array+i-1);
        trocas++;
        trocou = 1;
      }
      comparacoes++;
    }
    inicio++;
  }
  log->trocas = trocas;
  log->comparacoes = comparacoes;

}

void combsort(int* array, int array_size, struct log_info* log){
  int trocas = 0;
  int comparacoes = 0;

  // seu código aqui
  int gap = array_size;
  char trocou = 1;      // Determina quando parar de rodar, quando nenhuma troca for feita
  while(trocou || gap > 1){
    trocou = 0;
    for (int i = 0; i + gap <= array_size; i++){
        if(array[i] > array[i+gap]) {
            swap(array+i, array+i+gap);
            trocas++;
            trocou = 1;
        }
        comparacoes++;
    }
    gap /= 1.3;
  }
  log->trocas = trocas;
  log->comparacoes = comparacoes;
}

// *****************************************************************************
// Quicksort 2:

// elabore sua versão do quicksort a seguir:
void quicksort2(int* array, int array_size, struct log_info* log){
  log->trocas = 0;
  log->comparacoes = 0;

  // todo
  quicksort2_aux(array, 0, array_size-1, log);
}

void quicksort2_aux(int* array, int inicio, int fim, struct log_info* log){
  int p;
  if(inicio < fim){
    p = particiona2(array, inicio, fim, log);
    quicksort2_aux(array, inicio, p-1, log);
    quicksort2_aux(array, p+1, fim, log);
  }
}

int particiona2(int* array, int inicio, int fim, struct log_info* log){
  int trocar, comparacao, pivo;
  pivo = (inicio + fim)/2;
  
  // Joga o pivô para o fim do array
  swap(array+pivo, array+fim);
  pivo = fim;

  trocar = inicio - 1;
  comparacao = inicio;

  while(comparacao != fim){
    if(array[comparacao] < array[pivo]){
      trocar++;
      swap(array+comparacao, array+trocar);
      log->trocas++;
    }
    log->comparacoes++;
    comparacao++;
  }
  
  trocar++;
  swap(array+trocar, array+pivo);
  return trocar;
}

// *****************************************************************************
// Quicksort 3:

// elabore sua versão do quicksort a seguir:
void quicksort3(int* array, int array_size, struct log_info* log){
  log->trocas = 0;
  log->comparacoes = 0;

  // todo
  quicksort3_aux(array, 0, array_size-1, log);
}

void quicksort3_aux(int* array, int inicio, int fim, struct log_info* log){
  int p;
  if(inicio < fim){
    p = particiona3(array, inicio, fim, log);
    quicksort3_aux(array, inicio, p-1, log);
    quicksort3_aux(array, p+1, fim, log);
  }
}

int particiona3(int* array, int inicio, int fim, struct log_info* log){
  int trocar, comparacao, pivo;
  pivo = (inicio + fim)/2;
  
  // Joga o pivô para o fim do array
  swap(array+pivo, array+fim);
  pivo = fim;

  trocar = inicio - 1;
  comparacao = inicio;

  // Para impedir que elementos iguais ao pivo fiquem sempre do mesmo lado dele, uma flag para distribuir iguais é criada.
  unsigned char iguais = 0;

  while(comparacao != fim){
    if(array[comparacao] < array[pivo]){
      trocar++;
      swap(array+comparacao, array+trocar);
      log->trocas++;
    }
    else {
      log->comparacoes++;
      if (array[comparacao] == array[pivo]){
        if (iguais) {
          trocar++;                             // Se já houve um elemento igual, adiciona este à esquerda do pivo
          swap(array+comparacao, array+trocar);
          log->trocas++;
        }
        iguais ? iguais-- : iguais++;   // Se iguais é 1, decrementa para 0. Se não, incrementa para 1
      }
    }
    log->comparacoes++;
    comparacao++;
  }
  
  trocar++;
  swap(array+trocar, array+pivo);
  return trocar;
}
