
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Leonardo Mercado de Carlos
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 07/12/2026
Objetivo    : Executar comandos de inserção, remoção, busca e impressão de árvores binárias
Dificuldade : Médio/Difícil
Uso de IA   : Compilador, debug e rubber duck
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TNode {
    struct TNode *l;
    struct TNode *r;
    int n;
} Node;

Node* createNode(int n) {
    Node *newNode = (Node *) malloc(sizeof(Node));

    newNode->l = NULL;
    newNode->r = NULL;
    newNode->n = n;
    return newNode;
}

int searchTree(Node *head, int n) {
    if (head == NULL) return 0;
    if (n == head->n) return 1;

    if (n > head->n) {
        return searchTree(head->r, n);
    } else {
        return searchTree(head->l, n);
    }
}

void insert(Node **head, int n) {
    if (*head == NULL) {
        *head = createNode(n);
        return;
    }

    if (n > (*head)->n) {
        insert(&(*head)->r, n);
    } else if (n < (*head)->n) {
        insert(&(*head)->l, n);
    }
}


Node* findMax(Node *root) {
    if (root->r == NULL) return root;
    return findMax(root->r);
}

void removeNode(Node **root, int n) {
    if (*root == NULL) return;

    if (n < (*root)->n) {
        removeNode(&(*root)->l, n);
    }
    else if (n > (*root)->n) {
        removeNode(&(*root)->r, n);
    }
    else {
        Node *temp = *root;

        if (temp->l == NULL) {
            *root = temp->r;
            free(temp);
        }
        else if (temp->r == NULL) {
            *root = temp->l;
            free(temp);
        }
        else {
            Node *predecessor = findMax(temp->l);
            temp->n = predecessor->n;
            removeNode(&temp->l, predecessor->n);
        }
    }
}


void printPre(Node *head, int *first) {
    if (head == NULL) return;

    if (!(*first)) printf(" ");
    printf("%d", head->n);
    *first = 0;

    printPre(head->l, first);
    printPre(head->r, first);
}

void printIn(Node *head, int *first) {
    if (head == NULL) return;

    printIn(head->l, first);

    if (!(*first)) printf(" ");
    printf("%d", head->n);
    *first = 0;

    printIn(head->r, first);
}

void printPost(Node *head, int *first) {
    if (head == NULL) return;

    printPost(head->l, first);
    printPost(head->r, first);

    if (!(*first)) printf(" ");
    printf("%d", head->n);
    *first = 0;
}

void freeTree(Node *head) {
    if (head == NULL) return;

    freeTree(head->l);
    freeTree(head->r);
    free(head);
}

int main() {
    char command[10];
    int n;
    Node *head = NULL;

    while (scanf("%9s", command) == 1) {

        if (!strcmp(command, "I")) {
            scanf("%d", &n);
            insert(&head, n);
        }
        else if (!strcmp(command, "R")) {
            scanf("%d", &n);
            removeNode(&head, n);
        }
        else if (!strcmp(command, "P")) {
            scanf("%d", &n);

            if (searchTree(head, n)) {
                printf("%d existe\n", n);
            } else {
                printf("%d nao existe\n", n);
            }
        }
        else if (!strcmp(command, "PREFIXA")) {
            int first = 1;
            printPre(head, &first);
            printf("\n");
        }
        else if (!strcmp(command, "INFIXA")) {
            int first = 1;
            printIn(head, &first);
            printf("\n");
        }
        else if (!strcmp(command, "POSFIXA")) {
            int first = 1;
            printPost(head, &first);
            printf("\n");
        }
    }

    freeTree(head);
    return 0;
}
