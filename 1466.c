/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Leonardo Mercado de Carlos
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 05/12/2026
Objetivo    : Imprimir arvore binária por nível
Dificuldade : Médio
Uso de IA   : Compilador, Debug e Rubber duck
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct TNode {
    struct TNode *l;
    struct TNode *r;
    int n;
} Node;

Node* createNode() {
    Node *newNode = (Node *) malloc(sizeof(Node)); 

    newNode->l = NULL;
    newNode->r = NULL;
    newNode->n = -1;
    return newNode;
}

int insert(Node *head, int n, int lvl) {
    if (head->n == -1) {
        head->n = n;
        return lvl;
    }
    if (n > head->n) {
        if (head->r == NULL) {
            head->r = createNode();
            head->r->n = n;
            return lvl+1;
        }
        return insert(head->r, n, lvl+1);
    } else {
        if (head->l == NULL) {
            head->l = createNode();
            head->l->n = n;
            return lvl+1;
        }
        return insert(head->l, n, lvl+1);
    }
}

int compare(const void *a, const void *b) {
    int x = *(int *)a;
    int y = *(int *)b;

    return (x > y) - (x < y);
}

int main() {
    int c;
    scanf("%d", &c);
    for (int p=0; p<c; p++) {
        int d;
        scanf("%d", &d);

        int levels[500][500] = {0};
        int sizes[500] = {0};
        int lastLvl = 0;
        Node *head = createNode();

        for (int q=0; q<d; q++) {
            int n;
            scanf("%d", &n);

            int lvl = insert(head, n, 0);
            if (lvl > lastLvl) lastLvl = lvl;

            sizes[lvl]++;
            levels[lvl][sizes[lvl]-1] = n;
        }

        printf("Case %d:\n", p+1);
        for (int i = 0; i <= lastLvl; i++) {
            qsort(levels[i], sizes[i], sizeof(int), compare);
            for (int j = 0; j < sizes[i]; j++) {
                if (i != 0 || j != 0) printf(" ");
                printf("%d", levels[i][j]);
            }
        }
        printf("\n\n");
    }
}