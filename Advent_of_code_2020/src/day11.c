#include <stdio.h>
#include <string.h>
#include "../../lib/grid.h"

int count_vois1(Grid* g, int i, int j) {
    int nb = 0;
    for (int k = 0; k < 8; k++) {
        int ni = i + DIR8[k][0];
        int nj = j + DIR8[k][1];
        if (grid_in_bounds(g, ni, nj) && g->cells[ni][nj] == '#') {
            nb++;
        }
    }
     return nb;
}

int count_vois2(Grid* g, int i, int j) {
    int nb = 0;
    for (int k = 0; k < 8; k++) {
        int ni = i + DIR8[k][0];
        int nj = j + DIR8[k][1];
        while(grid_in_bounds(g, ni, nj) && g->cells[ni][nj] == '.') {
            ni += DIR8[k][0];
            nj += DIR8[k][1];
        }
        if (grid_in_bounds(g, ni, nj) && g->cells[ni][nj] == '#') {
            nb++;
        }

    }
    return nb;
}

void life(Grid* g,Grid* g_temp,int (*count_vois) (Grid*,int,int), int nb_auto) {
    if(!g || !g->cells || !g_temp || !g_temp->cells) {
        return;
    }
    for(int i=0;i<g->rows; i++) {
        for(int j=0;j<g->cols; j++) {
            int n = count_vois(g,i,j);
            if(g->cells[i][j] == '#' && n >= nb_auto) {
                g_temp->cells[i][j] = 'L';
            }
            if(g->cells[i][j] == 'L' && n == 0) {
                g_temp->cells[i][j] = '#';
            }   
        }
    }
}

int count_seat(Grid* g) {
    if(!g || !g->cells) {
        return 0;
    }
    int nb = 0;
    for(int i=0;i<g->rows; i++) {
        for(int j=0;j<g->cols; j++) {
            if(g->cells[i][j] == '#') {
                nb++;
            }
        }
    }
    return nb;
}


void lire_fichier(FILE* fichier) {
    int res1 = 0;
    long long res2 = 1;
    Grid* g = grid_load(fichier); 
    Grid* g_temp = grid_copy(g);
    Grid* g_original = grid_copy(g);
    while(1) {
        life(g,g_temp,count_vois1,4);
        if(grid_equals(g,g_temp)) {
            break;
        }
        grid_free(g);
        g = g_temp;
        g_temp = grid_copy(g);

    }
    res1 = count_seat(g_temp);
    grid_free(g);
    grid_free(g_temp);

    g = g_original;
    g_temp = grid_copy(g_original);
    while(1) {
        life(g,g_temp,count_vois2,5);
        if(grid_equals(g,g_temp)) {
            break;
        }
        grid_free(g);
        g = g_temp;
        g_temp = grid_copy(g);
    }
    res2 = count_seat(g_temp);
    printf("P1 : %d\n", res1);
    printf("P2 : %lld\n", res2);
    grid_free(g_temp);
    grid_free(g);
} 


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday11.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}