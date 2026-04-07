/* programa em C que organiza uma 
sequencia de notas em um min heap
para descobrir qual eh a menor nota 
para estar entre os melhores candidatos*/

#include <stdio.h>
#include <stdlib.h>

//funcao para trocar os elementos
void trocar(double *a, double *b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}

//funcao para descer um elemento no min heap 
void heapify_descida(double *heap, int tamanho, int indice) {
    int menor = indice;
    int esquerda = 2 * indice + 1;
    int direita = 2 * indice + 2;

    //encontra o menor dos filhos da esquerda
    if (esquerda < tamanho && heap[esquerda] < heap[menor]) {
        menor = esquerda;
    }

    //encontra o menor dos filhos da direita
    if (direita < tamanho && heap[direita] < heap[menor]) {
        menor = direita;
    }

    //se encontrar um filho menor que o pai, troca os valores
    if (menor != indice) {
        trocar(&heap[indice], &heap[menor]);
        heapify_descida(heap, tamanho, menor);
    }
}

//funcao que sobe um elemento no min heap
void heapify_subida(double *heap, int indice) {
    int pai = (indice - 1) / 2;

    //se o pai for maior que o filho, troca
    if (indice > 0 && heap[pai] > heap[indice]) {
        trocar(&heap[indice], &heap[pai]);
        heapify_subida(heap, pai);
    }
}

//funcao para inserir um elemento no min heap
void inserir(double *heap, int *tamanho, int capacidade, double valor) {
    //caso 1 - heap nao esta cheio
    if (*tamanho < capacidade) {
        heap[*tamanho] = valor;
        (*tamanho)++;
        heapify_subida(heap, (*tamanho) - 1);
    }
    //caso 2 - heap esta cheio e o novo valor e menor que o menor dos K maiores
    else if (valor > heap[0]) {
        heap[0] = valor;
        heapify_descida(heap, capacidade, 0);
    }
}

int main() {
    //variaveis
    int vagas, segunda_fase, concorrentes;
    double nota;
    int i, j;

    //entrada das vagas
    scanf("%d", &vagas);

    //le as pessoas na segunda fase e o numero de concorrentes
    for (i = 0; i < vagas; i++) {
        scanf("%d %d", &segunda_fase, &concorrentes);

        //cria um vetor para armazenar as notas
        double *heap = (double *)malloc(segunda_fase * sizeof(double));
        int tamanho_heap = 0;

        //verifica se a memoria foi alocada
        if (heap == NULL) {
            return 1;
        }

        //le as notas
        for (j = 0; j < concorrentes; j++) {
            scanf("%lf", &nota);
            inserir(heap, &tamanho_heap, segunda_fase, nota);
        }

        //a maior nota é o menor elemento do heap
        double resultado = heap[0];

        //saida
        printf("%.2f\n", resultado);

        //libera memoria
        free(heap);
    }

    return 0;
}