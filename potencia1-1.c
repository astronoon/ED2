/*programa em C que faz a potencia entre dois numeros inteiros*/
#include <stdio.h>

int main() {
    //declarcao das variaveis
    int base_original, base_normalizada;
    long long  expoente;
    int resultado = 1;

    //entrada das variaveis
    scanf("%d %lld", &base_original, &expoente);

    //padronizacao da base
    base_normalizada = base_original % 1000;

    //calculo da potencia
    while (expoente > 0){
        //verifica se eh impar
        if (expoente % 2 == 1) {
            resultado = (resultado * base_normalizada) % 1000;
        }
        //eleva ao quadrado
        base_normalizada = (base_normalizada * base_normalizada) % 1000;
        //divide para processar o proximo bit
        expoente /=2;
    }

    //saida do programa
    printf("%d\n", resultado);

    return 0;
}
