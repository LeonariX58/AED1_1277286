#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int countDigits(int n) {
    if (n == 0) return 1;

    int counter = 0;
    while (n != 0) {
        n /= 10;
        counter++;
    }
    return counter;
}

void printSpaces(int n) {
    for (int i = 0; i < n; i++) {
        printf(" ");
    }
}

int **buildMatrix(int n) {
    int **matrix = (int **) malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        matrix[i] = (int *) malloc(n *sizeof(int));
        for (int j = 0; j < n; j++) {
            matrix[i][j] = (int) round(pow(2.0, i+j));
        }
    }
    return matrix;
}

void printMatrix(int **matrix, int n) {
    int T = countDigits(matrix[n-1][n-1]);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (j != 0) printf(" "); 
            printSpaces(T - countDigits(matrix[i][j]));
            printf("%d", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    do {
        int n;

        scanf("%d", &n);
        if (n == 0) break;

        int **matrix = buildMatrix(n);
        printMatrix(matrix, n);
        printf("\n");
    } while(1);
}