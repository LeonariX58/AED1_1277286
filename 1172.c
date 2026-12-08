/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Leonardo Mercado de Carlos
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 08/12/2026
Objetivo    : Ler um vetor de 10 elementos, trocar numeros menores que 1 por 1 e imprimir
Dificuldade : Muito fácil
Uso de IA   : Nada
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *x = (int *) malloc(10*sizeof(int));

    for (int i = 0; i < 10; i++) {
        scanf("%d", &x[i]);
        if (x[i] <= 0) x[i] = 1;
        printf("X[%d] = %d\n", i, x[i]);
    }
}