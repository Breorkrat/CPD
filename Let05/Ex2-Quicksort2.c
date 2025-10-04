#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

struct log_info{
  int comparacoes;
  int trocas;
  double tempo;
  int tamanho;
  char sigla[5];
  char tipo;
};


// Tamanho do array
#define SIZE 1000000UL   // 1000000UL                                                         // Tamanho do array

void quicksort(int*, int, struct log_info*);
void quicksort_aux(int*, int, int, struct log_info*);
int particiona(int*, int, int, struct log_info*);

void quicksort2(int*, int, struct log_info*);
void quicksort2_aux(int*, int, int, struct log_info*);
int particiona2(int*, int, int, struct log_info*);

void swap(int *, int *);

int main(void){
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

  return 0;
}

// *****************************************************************************
// Funções de Ordenação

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
