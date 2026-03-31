/*programa em C que ajuda o pai
a organizar os brinquedos de sua filha
na ordem de que ela gostaria*/

#include <stdio.h>
#include <stdlib.h>

//define os tamanhos
#define maximo_cores 7
#define tamanho_cor 20

//estrutura brinquedo
typedef struct {
    int indice;
    char cor[tamanho_cor];
    float comprimento;
    float nota;
} brinquedo;

//compara as cores
int compara_cor(const char* cor1, const char* cor2) {
    int i = 0;

    while (cor1[i] != '\0' && cor2[i] != '\0') {
        if (cor1[i] != cor2[i]) {
            return (cor1[i] - cor2[i]);
        }
        i++;
    }

    return (cor1[i] - cor2[i]);
}

//ordem das cores
int cor_ordem(const char* cor) {
    const char* cores[maximo_cores] = {
        "amarelo", "azul", "branco",
        "preto", "rosa", "verde", "vermelho"
    };

    for (int i = 0; i < maximo_cores; i++) {
        if (compara_cor(cor, cores[i]) == 0) {
            return (i);
        }
    }

    return (maximo_cores);
}

//verifica qual vem primeiro
int vem_antes(brinquedo primeiro, brinquedo segundo) {
    int ordem_primeiro = cor_ordem(primeiro.cor);
    int ordem_segundo = cor_ordem(segundo.cor);

    //ordena por cor
    if (ordem_primeiro < ordem_segundo) {
        return (1);
    } else if (ordem_primeiro > ordem_segundo) {
        return (0);
    }

    //ordena por comprimento
    if (primeiro.comprimento < segundo.comprimento) {
        return (1);
    } else if (primeiro.comprimento > segundo.comprimento) {
        return (0);
    }

    //ordena por nota
    if (primeiro.nota > segundo.nota) {
        return (1);
    } else if (primeiro.nota < segundo.nota) {
        return (0);
    }

    //ordena por indice
    if (primeiro.indice < segundo.indice) {
        return (1);
    } else if (primeiro.indice > segundo.indice) {
        return (0);
    }

    return (0);
}

//função merge para intercalar duas metades ordenadas
void merge(brinquedo* v, int esquerda, int meio, int direita, brinquedo* temp) {
    int i = esquerda;
    int j = meio + 1;
    int k = esquerda;
    
    //intercala as duas metades
    while (i <= meio && j <= direita) {
        if (vem_antes(v[i], v[j]) == 1) {
            temp[k] = v[i];
            i++;
        } else {
            temp[k] = v[j];
            j++;
        }
        k++;
    }
    
    //copia o restante da metade esquerda
    while (i <= meio) {
        temp[k] = v[i];
        i++;
        k++;
    }
    
    //copia o restante da metade direita
    while (j <= direita) {
        temp[k] = v[j];
        j++;
        k++;
    }
    
    //copia de volta para o vetor original
    for (int i = esquerda; i <= direita; i++) {
        v[i] = temp[i];
    }
}

//funcao recursiva do merge sort
void merge_sort(brinquedo* v, int esquerda, int direita, brinquedo* temp) {
    if (esquerda < direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        
        //ordena a metade esquerda
        merge_sort(v, esquerda, meio, temp);
        
        //ordena a metade direita
        merge_sort(v, meio + 1, direita, temp);
        
        //intercala as duas metades
        merge(v, esquerda, meio, direita, temp);
    }
}

int main() {
    //variaveis
    int quantidade;

    //entrada da quantidade
    scanf("%d", &quantidade);

    //ponteiro de brinquedo
    brinquedo* v = malloc(quantidade * sizeof(brinquedo));

    //ponteiro temporario auxiliar
    brinquedo* temp = malloc(quantidade * sizeof(brinquedo));

    //verifica se a alocação foi bem sucedida
    if (v == NULL || temp == NULL) {
        free(v);
        free(temp);
        return 1;
    }

    //entrada dos dados
    for (int i = 0; i < quantidade; i++) {
        scanf("%s %f %f", v[i].cor, &v[i].comprimento, &v[i].nota);
        v[i].indice = i;
    }

    //ordenacao por merge sort
    merge_sort(v, 0, quantidade - 1, temp);

    //saida
    for (int i = 0; i < quantidade; i++) {
        printf("%d;", v[i].indice);
    }

    //libera a memória
    free(v);
    free(temp);
    
    return 0;
}