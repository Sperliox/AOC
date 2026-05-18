#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define NB_LIGNES 5


typedef enum { NODE_INT, NODE_OP } NodeType;

typedef struct stack {
    NodeType kind;
    int number;
    char op;
    struct stack *next;
} stack;

stack* tab_stack[500];

void push_int(stack **s, int value) {
    stack *n = malloc(sizeof(stack));
    n->kind = NODE_INT;
    n->number = value;
    n->next = *s;
    *s = n;
}

void push_op(stack **s, char op) {
    stack *n = malloc(sizeof(stack));
    n->kind = NODE_OP;
    n->op = op;
    n->next = *s;
    *s = n;
}

stack* pop_node(stack **s) {
    if (*s == NULL) return NULL;
    stack *top = *s;
    *s = top->next;
    return top;
}

long mult(stack **s) {
    long val = 1;
    stack *node;
    while ((node = pop_node(s)) != NULL) {
        if (node->kind == NODE_INT)
            val *= node->number;
        free(node);
    }
    return val;
}

long add(stack **s) {
    long val = 0;
    stack *node;
    while ((node = pop_node(s)) != NULL) {
        if (node->kind == NODE_INT){
            val += node->number;
        }
        free(node);
    }
    return val;
}


long traiter_fichier(FILE* f, long (*mult)(stack **), long (*add)(stack **)){
    char *buffer = NULL;
    size_t buffer_size = 0;
    ssize_t line_length;
    char *lignes[NB_LIGNES];
    int nb_cols = 0;
    for (int i = 0; i < NB_LIGNES; i++) {
        if ((line_length = getline(&buffer, &buffer_size, f)) == -1) {
            fprintf(stderr, "Erreur : le fichier a moins de 5 lignes.\n");
            free(buffer);
            return -1;
        }
        lignes[i] = strdup(buffer);
    }
    free(buffer);

    // Compter le nombre de colonnes
    char *temp = strdup(lignes[NB_LIGNES - 1]);
    char *token = strtok(temp, " \t\n");
    while (token) {
        nb_cols++;
        token = strtok(NULL, " \t\n");
    }
    free(temp);

    // Initialiser les piles
    stack *tab_stack[nb_cols];
    for (int i = 0; i < nb_cols; i++) {
        tab_stack[i] = NULL;
    }

    // Empiler les nombres
    for (int i = NB_LIGNES - 2; i >= 0; i--) {
        temp = strdup(lignes[i]);
        token = strtok(temp, " \t\n");
        for (int col = 0; col < nb_cols && token; col++) {
            long value = strtol(token, NULL, 10);
            push_int(&tab_stack[col], value);
            token = strtok(NULL, " \t\n");
        }
        free(temp);
    }

    // Empiler les opérateurs
    temp = strdup(lignes[NB_LIGNES - 1]);
    token = strtok(temp, " \t\n");
    for (int col = 0; col < nb_cols && token; col++) {
        push_op(&tab_stack[col], token[0]);
        token = strtok(NULL, " \t\n");
    }
    free(temp);

    // Libérer les lignes temporaires
    for (int i = 0; i < NB_LIGNES; i++) {
        free(lignes[i]);
    }

    // Calculer le résultat
    long res = 0;
    for (int i = 0; i < nb_cols; i++) {
        stack *op_node = pop_node(&tab_stack[i]);
        if (op_node) {
            if (op_node->kind == NODE_OP && op_node->op == '*') {
                res += mult(&tab_stack[i]);
            } else {
                res += add(&tab_stack[i]);
            }
            free(op_node);
        }
    }

    return res;
}


int main(void) {
    FILE *fichier = fopen("entree/docday6.txt", "r");
    if (!fichier) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    long long nb = traiter_fichier(fichier,mult,add);
    printf("%lld\n", nb);
    fclose(fichier);
    return 0;
}
