/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Leonardo Mercado de Carlos
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 07/12/2026
Objetivo    : Imprimir o menor custo te pedágio (peso de arestas) com restrições 
Dificuldade : Estruturar e visualizar nas matrizes o problema
Uso de IA   : Debug, rubber duck,  função dijkstra e ajuda com indexação
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000

int **createMatrix(int n) {
    int **matrix = (int **) malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++) {
        int *rows = (int *) malloc(n * sizeof(int));
        matrix[i] = rows;
        for (int j = 0; j < n; j++) {
            if (i == j) matrix[i][j] = 0;
            else matrix[i][j] = INF;
        }
    }
    return matrix;
}

int **copyMatrix(int **matrix, int n) {
    int **copy = createMatrix(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            copy[i][j] = matrix[i][j];
        }
    }

    return copy;
}

int **noRouteMatrix(int **matrix, int c, int n) {
    int **copy = copyMatrix(matrix, n);
    for (int i = 0; i < c-1; i++) {
        for (int j = 0; j < n; j++) {
            copy[j][i] = INF;
            copy[i][j] = INF;
        }
    }
    return copy;
}

int **onlyRouteMatrix(int **matrix, int c, int n) {
    int **copy = copyMatrix(matrix, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i < c || j == c-1) copy[i][j] = INF;
        }
    }
    return copy;
}

int routePrice(int **matrix, int a, int c) {
    int price = 0;
    for (int i = a; i < c-1; i++) {
        price += matrix[i+1][i];
    }
    return price;
}

int dijkstra(int **graph, int src, int dest, int n) {
    int *dist = (int *) malloc(n*sizeof(int));
    int *visited = (int *) malloc(n*sizeof(int));

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[src] = 0;

    for (int count = 0; count < n; count++) {
        // Find the unvisited vertex with the minimum distance
        int u = -1;
        int min_dist = INF;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }

        // Stop if no more reachable vertices exist or destination is reached
        if (u == -1 || u == dest) break;

        visited[u] = 1;

        // Update distances of adjacent vertices
        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] != INF && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // Return -1 if destination is unreachable
    return (dist[dest] == INF) ? -1 : dist[dest];
}

int main() {
    int n, m, c, k;

    do {
        scanf("%d %d %d %d", &n, &m, &c, &k);
        if (n == 0 && m ==0 &&  c == 0 &&  k == 0) return 0;

        int **matrix = createMatrix(n);
        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            matrix[u][v] = p;
            matrix[v][u] = p;
        }

        int least = INF;
        int **onlyRoute = onlyRouteMatrix(matrix, c, n);
        int **noRoute = noRouteMatrix(matrix, c, n);

        for (int i = 0; i < c-1; i++) {
            int dij = dijkstra(onlyRoute, k, i, n);
            if (dij == -1) continue;

            int price = dij + routePrice(matrix, i, c);
            if (price < least) least = price;
        }

        int noRoutePrice = dijkstra(noRoute, k, c-1, n);
        if (noRoutePrice == -1) noRoutePrice = INF;
        if (noRoutePrice < least) least = noRoutePrice;
        
        printf("%d\n", least);
    } while (1);
}