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
