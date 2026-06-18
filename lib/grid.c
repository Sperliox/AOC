#include <stdlib.h>
#include <string.h>
#include "grid.h"

Grid* grid_load(FILE* f) {
    Grid *g = malloc(sizeof(Grid));
    g->rows = 0;
    g->cols = 0;
    g->cells = NULL;

    char buffer[2048];
    int capacity = 16;
    g->cells = malloc(capacity * sizeof(char*));

    while (fgets(buffer, sizeof(buffer), f)) {
        int len = strlen(buffer);

        if (buffer[len - 1] == '\n')
            buffer[--len] = '\0';

        if (g->cols == 0)
            g->cols = len;

        if (g->rows == capacity) {
            capacity *= 2;
            g->cells = realloc(g->cells, capacity * sizeof(char*));
        }

        g->cells[g->rows] = malloc((len + 1) * sizeof(char));
        strcpy(g->cells[g->rows], buffer);

        g->rows++;
    }
    return g;
}

void grid_free(Grid *g) {
    for (int i = 0; i < g->rows; i++)
        free(g->cells[i]);
    free(g->cells);
    free(g);
}

int grid_in_bounds(Grid *g, int r, int c) {
    //if(!g) {
    //    printf("Error\n");
    //    return 0;
    //}
    return r >= 0 && r < g->rows && c >= 0 && c < g->cols;
}

char grid_get(Grid *g, int r, int c) {
    if (!grid_in_bounds(g, r, c)) return 0;
    return g->cells[r][c];
}

void grid_set(Grid *g, int r, int c, char val) {
    if (!grid_in_bounds(g, r, c)) return;
    g->cells[r][c] = val;
}

void grid_print(Grid *g) {
    for (int i = 0; i < g->rows; i++)
        printf("%s\n", g->cells[i]);
}

Grid* grid_copy(Grid* g) {
    if(!g || !g->cells) {
        return NULL;
    }
    Grid *g1 = malloc(sizeof(Grid));
    g1->rows = g->rows;
    g1->cols = g->cols;
    g1->cells = malloc(g1->rows * sizeof(char*));
    for(int i=0; i<g1->rows; i++){
        g1->cells[i] = malloc((g1->cols + 1) * sizeof(char));
        strcpy(g1->cells[i],g->cells[i]);
    }
    return g1;
}

int grid_equals(Grid* g1, Grid* g2) {
    if(!g1 || !g2 || !g1->cells || !g2->cells) {
        return 0;
    }
    if(g1->rows != g2->rows || g1->cols != g2->cols) {
        return 0;
    }
    for(int i=0; i<g1->rows; i++) {
        if(strcmp(g1->cells[i],g2->cells[i])) {
            return 0;
        }
    }
    return 1;
}

Grid* grid_init(char c, int cols, int rows) {
    Grid* g = malloc(sizeof(Grid));
    if (g == NULL) return NULL;
    g->rows = rows;
    g->cols = cols;
    g->cells = malloc(g->rows * sizeof(char*));
    if (g->cells == NULL) {
        free(g);
        return NULL;
    }
    for (int i = 0; i < g->rows; i++) {
        g->cells[i] = malloc(g->cols * sizeof(char));
        for (int j = 0; j < g->cols; j++) {
            g->cells[i][j] = c;
        }
    }
    return g;
}
