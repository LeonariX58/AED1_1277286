/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Leonardo Mercado de Carlos
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 05/12/2026
Objetivo    : Construir árvores binárias e imprimir em prefixa, infixa e posfixa
Dificuldade : Fácil
Uso de IA   : Compilador
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct TNode {
    struct TNode *l;
    struct TNode *r;
    int n;
} Node;

Node* createNode() {
   Node *newNode = (Node*) malloc(sizeof(Node));

   newNode->l = NULL;
   newNode->r = NULL;
   return newNode; 
}

void addToTree(Node *head, int n) {
    if (n > head->n) {
        if (head->r == NULL) {
            head->r = createNode();
            head->r->n = n;
            return;
        }
        addToTree(head->r, n);
    } else {
        if (head->l == NULL) {
            head->l = createNode();
            head->l->n = n;
            return;
        }
        addToTree(head->l, n);
    }
}

void printPre(Node *head) {
    if (head == NULL) return;

    printf(" %d", head->n);
    printPre(head->l);
    printPre(head->r);
}

void printIn(Node *head) {
    if (head == NULL) return;

    printIn(head->l);
    printf(" %d", head->n);
    printIn(head->r);
}

void printPost(Node *head) {
    if (head == NULL) return;

    printPost(head->l);
    printPost(head->r);
    printf(" %d", head->n);
}

int main() {
    int c;
    scanf("%d", &c);

    for (int i = 0; i < c; i++) {
        printf("Case %d:\n", i+1);
        int n;
        scanf("%d", &n);
        Node *head = createNode();
        for (int j = 0; j < n; j++) {
            int value;
            scanf("%d", &value);
            if (j == 0) head->n = value;
            else addToTree(head, value);
        }
        printf("Pre.:"); printPre(head); printf("\n");
        printf("In..:"); printIn(head); printf("\n");
        printf("Post:"); printPost(head); printf("\n");
        printf("\n");
    }
    return;
}