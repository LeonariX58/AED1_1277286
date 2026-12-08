/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Leonardo Mercado de Carlos
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 07/12/2026
Objetivo    : Imprimir a menor quantidade de passos para desenhar um labirinto
Dificuldade : Fazer o dfs contar
Uso de IA   : Debug, rubber duck
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

void dfs(int v, int n, int **mat, int *vis, int *count) {
    vis[v] = 1;

    for (int i = 0; i < n; i++) {
        if (mat[v][i] == 1 && !vis[i]) {
            (*count)++;
            dfs(i, n, mat, vis, count);
            (*count)++;
        }
    }
}

int **createMatrix(int v) {
    int **mat = (int **) malloc(v * sizeof(int *));

    for (int j = 0; j < v; j++) {
        mat[j] = (int *) malloc(v * sizeof(int));
        for (int k = 0; k < v; k++) {
            mat[j][k] = 0;
        }
    }

    return mat;
}

int main() {
    int t;
    scanf("%d", &t);

    for (int i = 0; i < t; i++) {
        int n, v, a;
        scanf("%d", &n);
        scanf("%d %d", &v, &a);

        int **matrix = createMatrix(v);

        for (int j = 0; j < a; j++) {
            int x, y;
            scanf("%d %d", &x, &y);
            
            matrix[x][y] = 1;
            matrix[y][x] = 1;
        }
        int *vis = (int *) calloc(v, sizeof(int));
        int counter = 0;
        dfs(n, v, matrix, vis, &counter);

        printf("%d\n", counter);
    }
}