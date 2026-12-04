#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../../lib/grid.h"




void traiter_fichier(FILE* fichier) {
    int nb_tree = 0;
    int nb_incl = 0;
    Grid* g = grid_load(fichier);

    for(int i=0; i<g->rows; i++) {
        for(int j=0; j<g->cols; j++) {
            if(g->cells[i][j] != '#') continue;

            for(int a=0; i+a < g->rows; a++) {
                for(int b=1; j+b < g->cols; b++) {
                    if(g->cells[i+a][j+b] != '#') continue;
                    if(i-b < 0 || j+a+b >= g->cols || i+a-b < 0) continue;
                    if(g->cells[i-b][j+a] == '#' && g->cells[i+a-b][j+a+b] == '#') {
                        nb_incl++;
                        if(a==0) nb_tree++;
                    }
                }
            }
        }
    }

    grid_free(g);
    printf("P1 : %d\n",nb_tree);
    printf("P1 : %d\n",nb_incl);
}



    int main(void) {
        FILE* fichier;
        fichier = fopen("entree/docday3.txt", "r");
        if (fichier == NULL) {
            fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
            return 1;
        }
        traiter_fichier(fichier);
        fclose(fichier);
        return 0;
    }