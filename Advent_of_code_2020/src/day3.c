#include <stdio.h>
#include <string.h>
#include "../../lib/grid.h"


int check_tree(Grid* g, int nb_row, int nb_col){
    int res = 0;
    int col = 0;
    int row = 0;
    while(row < g->rows){
        if(grid_get(g, row, col) == '#'){
            res ++;
        }
        row+=nb_row;
        col = (col + nb_col)%(g->cols);
    }
    return res;
}

void lire_fichier(FILE* fichier) {
    int res1 = 0;
    long long res2 = 1;
    Grid* g = grid_load(fichier); 
    res1 = check_tree(g,1,3);
    res2*= check_tree(g, 1,1);
    res2*= check_tree(g, 1,5);
    res2*= check_tree(g, 1,7);
    res2*= check_tree(g, 2,1);
    res2*=res1;
    printf("P1 : %d\n", res1);
    printf("P2 : %lld\n", res2);
    grid_free(g);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday3.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}