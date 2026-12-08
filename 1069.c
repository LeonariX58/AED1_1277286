/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Leonardo Mercado de Carlos
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 08/12/2026
Objetivo    : Contar quantos <> tem
Dificuldade : Média
Uso de IA   : Debug e rubber ruck
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TNode {
    struct TNode *next;
    char value;
} Node;

typedef struct {
    Node *top;
} Stack;

void initialize(Stack *stack) {
    stack->top = NULL;
}

int isEmpty(Stack *stack) {
    return stack->top == NULL;
}

void push(Stack *stack, char value) {
    Node *newNode = (Node *) malloc(sizeof(Node));

    newNode->value = value;
    newNode->next = stack->top;
    stack->top = newNode;
}

void pop(Stack *stack) {
    if (!isEmpty(stack)) {
        Node *aux = stack->top;
        stack->top = stack->top->next;
        free(aux);
    }
}

int countDiamonds(char *sand) {
    Stack stack;
    initialize(&stack);

    int diamonds = 0;

    for (int i = 0; sand[i] != '\0'; i++) {
        if (sand[i] == '<') {
            push(&stack, '<');
        }
        else if (sand[i] == '>' && !isEmpty(&stack)) {
            pop(&stack);
            diamonds++;
        }
    }

    return diamonds;
}

int main() {
    int n;
    char sand[1001];

    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%s", sand);

        printf("%d\n", countDiamonds(sand));
    }

    return 0;
}
