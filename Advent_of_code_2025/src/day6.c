#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include "../../lib/stack.h"
#include "../../lib/dynamique_tab.h"

#define NB_LIGNES 4


typedef enum { NODE_INT, NODE_OP } NodeType;

typedef struct {
    NodeType kind;
    long n;
    char op;
}Data;

long calcul(Stack* s, char op) {
    long val = 0;
    if (op == '*') {
        val = 1;
    }
    Data node;
    while (s->top != -1) {
        stack_pop(s, &node);
        if (node.kind == NODE_INT){
            if(op == '*') {
                val*= node.n;
            }
            else {
                val+= node.n;
            }
        }
    }
    return val;
}

long traiter_fichier(FILE* f) {
    char *buffer = NULL;
    size_t buffer_size = 0;
    ssize_t line_length;
    char *lignes[NB_LIGNES];
    int nb_cols = 0;
    for (int i = 0; i < NB_LIGNES; i++) {
        if ((line_length = getline(&buffer, &buffer_size, f)) == -1) {
            fprintf(stderr, "Erreur : le fichier a moins de %d lignes.\n", NB_LIGNES);
            free(buffer);
            for (int j = 0; j < i; j++) {
                free(lignes[j]);
            }
            return -1;
        }
        lignes[i] = strdup(buffer);
    }
    free(buffer);

    char *temp = strdup(lignes[NB_LIGNES - 1]);
    char *token = strtok(temp, " \t\n");
    while (token) {
        nb_cols++;
        token = strtok(NULL, " \t\n");
    }
    free(temp);

    Stack** stacks = malloc(nb_cols * sizeof(Stack*));
    for (int col = 0; col < nb_cols; col++) {
        stacks[col] = stack_create(10, sizeof(Data));
    }

    for (int i = NB_LIGNES - 2; i >= 0; i--) {
        temp = strdup(lignes[i]);
        token = strtok(temp, " \t\n");
        for (int col = 0; col < nb_cols && token; col++) {
            long value = strtol(token, NULL, 10);
            Data d;
            d.kind = NODE_INT;
            d.n = value;
            stack_push(stacks[col], &d);
            token = strtok(NULL, " \t\n");
        }
        free(temp);
    }

    // Push operators onto the stacks (from the last line)
    temp = strdup(lignes[NB_LIGNES - 1]);
    token = strtok(temp, " \t\n");
    for (int col = 0; col < nb_cols && token; col++) {
        Data d;
        d.kind = NODE_OP;
        d.op = token[0];
        stack_push(stacks[col], &d);
        token = strtok(NULL, " \t\n");
    }
    free(temp);

    // Free the lines
    for (int i = 0; i < NB_LIGNES; i++) {
        free(lignes[i]);
    }

    // Calculate the result
    long res = 0;
    for (int col = 0; col < nb_cols; col++) {
        if (!stack_empty(stacks[col])) {
            Data op_node;
            stack_pop(stacks[col], &op_node);
            if (op_node.kind == NODE_OP) {
                res += calcul(stacks[col],op_node.op);
            }
        }
    }
    for (int col = 0; col < nb_cols; col++) {
        stack_free(stacks[col]);
    }
    free(stacks);

    return res;
}


int main(void) {
    FILE *fichier = fopen("test.txt", "r");
    if (!fichier) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    long res1 = traiter_fichier(fichier);
    rewind(fichier);
    long res2 = traiter_fichier(fichier);
    printf("P1 : %ld\n", res1);
    printf("P2 : %ld\n", res2);
    fclose(fichier);
    return 0;
}
