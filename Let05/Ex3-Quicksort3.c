#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<math.h>
#include<stdbool.h>

struct log_info{
  int comparacoes;
  int trocas;
  double tempo;
  int tamanho;
  char sigla[5];
  char tipo;
};

// Tamanho do array
#define SIZE 100000UL                                                          // Tamanho do array

void quicksort(int*, int, struct log_info*);
void quicksort_aux(int*, int, int, struct log_info*);
int particiona(int*, int, int, struct log_info*);
void quicksort3(int*, int, struct log_info*);
void quicksort3_aux(int*, int, int, struct log_info*);
int particiona3(int*, int, int, struct log_info*);

void swap(int *, int *);

int main(void){
  struct log_info results;
  int* tmp_array;
  clock_t t;
  int i;

  // cria e inicializa array crescente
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
