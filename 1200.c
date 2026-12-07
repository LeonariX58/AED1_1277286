/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Leonardo Mercado de Carlos
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 05/12/2026
Objetivo    : Executar "comandos" de inserção, busca e impressão de árvores binárias
Dificuldade : Médio
Uso de IA   : Compilador e Debug
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TNode {
    struct TNode *l;
    struct TNode *r;
    char n;
} Node;

Node* createNode() {
    Node *newNode = (Node *) malloc(sizeof(Node)); 

    newNode->l = NULL;
    newNode->r = NULL;
    newNode->n = -1;
    return newNode;
}

int searchTree(Node *head, char n) {
    if (head == NULL) return 0;
    if (n == head->n) return 1;

    if (n > head->n) {
        return searchTree(head->r, n);
    } else {
        return searchTree(head->l, n);
    }
}

void insert(Node *head, char n) {
    if (head->n == -1) {
        head->n = n;
        return;
    }
    if (n > head->n) {
        if (head->r == NULL) {
            head->r = createNode();
            head->r->n = n;
            return;
        }
        insert(head->r, n);
    } else {
        if (head->l == NULL) {
            head->l = createNode();
            head->l->n = n;
            return;
        }
        insert(head->l, n);
    }
    return;
}

void printPre(Node *head, int *first) {
    if (head == NULL) return;

    if (!(*first)) printf(" "); 
    printf("%c", head->n);
    *first = 0;

    printPre(head->l, first);
    printPre(head->r, first);
}

void printIn(Node *head, int *first) {
    if (head == NULL) return;
    printIn(head->l, first);

    if (!(*first)) printf(" "); 
    printf("%c", head->n);
    *first = 0;

    printIn(head->r, first);
}

void printPost(Node *head, int *first) {
    if (head == NULL) return;

    printPost(head->l, first);
    printPost(head->r, first);

    if (!(*first)) printf(" "); 
    printf("%c", head->n);
    *first = 0;
}

int main() {
    char line[100];
    Node *head = createNode();
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == 'I' && line[1] == ' ') {
            insert(head, line[2]);
        }
        if (line[0] == 'P' && line[1] == ' ') {
            if (searchTree(head, line[2])) {
                printf("%c existe\n", line[2]);
            } else {
                printf("%c nao existe\n", line[2]);
            }
        }
        int first = 1;
        if (!strcmp(line, "PREFIXA")) {
            printPre(head, &first);
            printf("\n");
        }
        if (!strcmp(line, "INFIXA")) {
            printIn(head, &first);
            printf("\n");
        }
        if (!strcmp(line, "POSFIXA")) {
            printPost(head, &first);
            printf("\n");
        }
    }
}