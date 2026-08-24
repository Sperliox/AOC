#include <stdio.h>
#include <stdlib.h>
#include "../../lib/dynamique_tab.h"
#include "../../lib/grid.h"

typedef struct {
    int x1,x2,y1,y2;
} Data;


int count_grille(Grid* g) {
    int res = 0;
    for(int i=0;i<g->rows;i++) {
        for(int j=0; j<g->cols; j++) {
            if (g->cells[i][j] >= '2') {
                res++;
            }
        }
    }
    return res;
}

void remplir_grille1(Grid* g, DynamicArray* tab) {
    int x_min,x_max,y_min,y_max;
    for(unsigned int i=0; i<tab->size; i++) {
        Data* d_curr = (Data*) tab->data[i];
        if(d_curr->x1 == d_curr->x2) {
            if(d_curr->y1 < d_curr->y2) {
                y_min = d_curr->y1;
                y_max = d_curr->y2;
            }
            else {
                y_min = d_curr->y2;
                y_max = d_curr->y1;
            }
            for(int y = y_min; y<=y_max; y++) {
                g->cells[d_curr->x1][y] = (g->cells[d_curr->x1][y] - '0') +1 + '0';
            }
        }
        if(d_curr->y1 == d_curr->y2) {
            if(d_curr->x1 < d_curr->x2) {
                x_min = d_curr->x1;
                x_max = d_curr->x2;
            }
            else {
                x_min = d_curr->x2;
                x_max = d_curr->x1;
            }
            for(int x = x_min; x<=x_max; x++) {
                g->cells[x][d_curr->y1] = (g->cells[x][d_curr->y1] - '0') +1 + '0';
            }
        }
    }
}

void remplir_grille2(Grid* g, DynamicArray* tab) {
    int x_min,x_max,y_min,y_max;
    for(unsigned int i=0; i<tab->size; i++) {
        Data* d_curr = (Data*) tab->data[i];
        if(d_curr->y1 < d_curr->y2) {
            y_min = d_curr->y1;
            y_max = d_curr->y2;
        }
        else {
            y_min = d_curr->y2;
            y_max = d_curr->y1;
        }
        if(d_curr->x1 < d_curr->x2) {
            x_min = d_curr->x1;
            x_max = d_curr->x2;
        }
        else {
            x_min = d_curr->x2;
            x_max = d_curr->x1;
        }
        if(d_curr->x1 == d_curr->x2) {
            for(int y = y_min; y<=y_max; y++) {
                g->cells[d_curr->x1][y] = (g->cells[d_curr->x1][y] - '0') +1 + '0';
            }
        }
        if(d_curr->y1 == d_curr->y2) {
            for(int x = x_min; x<=x_max; x++) {
                g->cells[x][d_curr->y1] = (g->cells[x][d_curr->y1] - '0') +1 + '0';
            }
        }
        if (d_curr->x1 != d_curr->x2 && d_curr->y1 != d_curr->y2) {
            int x_i = (d_curr->x2 > d_curr->x1) ? 1 : -1;
            int y_i = (d_curr->y2 > d_curr->y1) ? 1 : -1;
            for (int i = 0; i <= abs(d_curr->x2 - d_curr->x1); i++) {
                int x = d_curr->x1 + i * x_i;
                int y = d_curr->y1 + i * y_i;
                g->cells[x][y] = (g->cells[x][y] - '0') + 1 + '0';
            }
        }
    }
}

void traiter_fichier(FILE* fichier) {
    char ligne[100];
    int max_x = 0;
    int max_y = 0;
    DynamicArray* tab = dynamic_array_create(10, TYPE_DEFAULT);
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        Data* d = malloc(sizeof(Data));
        sscanf(ligne,"%d,%d -> %d,%d",&d->x1,&d->y1,&d->x2,&d->y2);
        if(d->x1 > max_x) {
            max_x = d->x1;
        }
        if(d->x2 > max_x) {
            max_x = d->x2;
        }
        if(d->y1 > max_y) {
            max_y = d->y1;
        }
        if(d->y2 > max_y) {
            max_y = d->y2;
        }
        dynamic_array_push(tab, d);
    }
    Grid* g = grid_init('0', max_x+1, max_y+1);
    remplir_grille1(g, tab);
    int n1 = count_grille(g);
    printf("P1 : %d\n",n1);
    grid_free(g);
    g = grid_init('0', max_x+1, max_y+1);
    remplir_grille2(g, tab);
    int n2 = count_grille(g);
    printf("P2 : %d\n",n2);
    grid_free(g);
    dynamic_array_destroy(tab);
    
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday5.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}