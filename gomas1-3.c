/*programa em C com merge sort que dada uma sequencia de
tamanhos de goma, imprima se o ganhador 
do jogo sera Fino ou Jaques*/

#include <stdio.h>
#include <stdlib.h>

//funcao merge para contar inversões
long long merge(int *vetor, int *temp, int esquerda, int meio, int direita) {
    int i = esquerda;
    int j = meio + 1;
    int k = esquerda;
    long long inversoes = 0;

    //intercala as duas metades
    while (i <= meio && j <= direita) {
        if (vetor[i] <= vetor[j]) {
            temp[k] = vetor[i];
            i++;
            k++;
        } else {
            temp[k] = vetor[j];
            j++;
            k++;
            inversoes += (meio - i + 1); //conta inversões
        }
    }

    //copia o restante da metade esquerda
    while (i <= meio) {
        temp[k] = vetor[i];
        i++;
        k++;
    }

    //copia o restante da metade direita
    while (j <= direita) {
        temp[k] = vetor[j];
        j++;
        k++;
    }

    //copia de volta para o vetor original
    for (int i = esquerda; i <= direita; i++) {
        vetor[i] = temp[i];
    }

    return inversoes;
}

//funcao recursiva do merge sort
long long merge_sort(int *vetor, int *temp, int esquerda, int direita) {
    long long inversoes = 0;

    //divide o vetor enquanto for possivel
    if (esquerda < direita) {
        int meio = esquerda + (direita - esquerda) / 2;

        //ordena a metade esquerda
        inversoes += merge_sort(vetor, temp, esquerda, meio);

        //ordena a metade direita
        inversoes += merge_sort(vetor, temp, meio + 1, direita);

        //intercala e soma inversoes
        inversoes += merge(vetor, temp, esquerda, meio, direita);
    }

    return inversoes;
}

//funcao para contar inversoes
long long contar_inversoes(int *vetor, int tamanho) {
    //vetor auxiliar
    int *temp = (int*) malloc(tamanho * sizeof(int));

    //chamada do merge sort
    long long inversoes = merge_sort(vetor, temp, 0, tamanho - 1);

    //libera memoria auxiliar
    free(temp);

    return inversoes;
}

int main() {
    //variavel
    int quantidade;

    //leitura da quantidade
    scanf("%d", &quantidade);

    //repete enquanto nao for zero
    while (quantidade != 0) {
        //aloca o vetor
        int *vetor = (int*) malloc(quantidade * sizeof(int));

        //leitura dos valores
        for (int i = 0; i < quantidade; i++) {
            scanf("%d", &vetor[i]);
        }

        //calcula inversoes
        long long inversoes = contar_inversoes(vetor, quantidade);

        //verifica paridade
        if (inversoes % 2 == 1) {
            printf("Jaques\n");
        } else {
            printf("Fino\n");
        }

        //libera memoria
        free(vetor);

        //nova quantidade
        scanf("%d", &quantidade);
    }

    return 0;
}