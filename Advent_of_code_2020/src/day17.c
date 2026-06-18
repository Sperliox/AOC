#include <stdio.h>
#include <stdlib.h>
#include "../../lib/grid.h"
#include "../../lib/dynamique_tab.h"

int DIR4D[80][4];

void init_dir4d() {
    int index = 0;
    for (int dw = -1; dw <= 1; dw++) {
        for (int dz = -1; dz <= 1; dz++) {
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dw == 0 && dz == 0 && dr == 0 && dc == 0) {
                        continue;
                    }
                    DIR4D[index][0] = dw;
                    DIR4D[index][1] = dz;
                    DIR4D[index][2] = dr;
                    DIR4D[index][3] = dc;
                    index++;
                }
            }
        }
    }
}

void libere_data(DynamicArray* t) {
    if(!t) return;
    for (unsigned long long i = 0; i < t->size; i++) {
        if (t->data[i]) {
            grid_free((Grid*) t->data[i]);
        }
    }
    free(t->data);
    free(t);
}

void libere_data_4d(DynamicArray* tab_4d) {
    if (!tab_4d) return;
    for (unsigned long long w = 0; w < tab_4d->size; w++) {
        DynamicArray* tab_z = (DynamicArray*)tab_4d->data[w];
        libere_data(tab_z); 
    }
    free(tab_4d->data);
    free(tab_4d);
}

int count_vois_3d(DynamicArray* tab, int z, int row, int col) {
    int nb = 0;
    for (int k = 0; k < 26; k++) {
        int nz = z + DIR3D[k][0];
        int nr = row + DIR3D[k][1];
        int nc = col + DIR3D[k][2];
        long long old_z = nz - 1;
        int r = nr - 1;
        int c = nc - 1;
        if (old_z >= 0 && old_z < (long long) tab->size) {
            Grid* g = (Grid*)tab->data[old_z];
            if (grid_in_bounds(g, r, c)) {
                if (g->cells[r][c] == '#') {
                    nb++;
                }
            }
        }
    }
    return nb;
}

long life_cube(Grid* g, int nb_stage) {
    DynamicArray* tab = dynamic_array_create(10, TYPE_DEFAULT);
    dynamic_array_push(tab, g);
    for(int stage = 0; stage < nb_stage; stage++) {
        unsigned long long new_size = tab->size + 2;
        DynamicArray* tab_temp = dynamic_array_create(new_size, TYPE_DEFAULT);
        Grid* base = (Grid*)tab->data[0];
        int new_rows = base->rows + 2;
        int new_cols = base->cols + 2;
        for(unsigned long long z = 0; z < new_size; z++) {
            Grid* grid_temp = grid_init('.', new_rows, new_cols);
            for(int row = 0; row < grid_temp->rows; row++) {
                for(int col = 0; col < grid_temp->cols; col++) {
                    int val = count_vois_3d(tab, z, row, col);
                    long long old_z = (long long)z - 1;
                    int old_row = row - 1 ;
                    int old_col = col - 1;
                    char state = '.';
                    if (old_z >= 0 && old_z < (long long)tab->size) {
                        Grid* g = (Grid*)tab->data[old_z];
                        if (grid_in_bounds(g, old_row, old_col)) {
                            state = g->cells[old_row][old_col];
                        }
                    }
                    if (state  == '#' && (val == 2 || val == 3)) {
                        grid_set(grid_temp, row, col, '#');
                    } else if (state == '.' && val == 3) {
                        grid_set(grid_temp, row, col, '#');
                    } else {
                        grid_set(grid_temp, row, col, '.');
                    }
                }
            }
            dynamic_array_push(tab_temp, grid_temp);
        }
        
        libere_data(tab);
        tab = tab_temp;
    }
    long active_cells = 0;
    for(unsigned long long z = 0; z < tab->size; z++) {
        Grid* g = (Grid*)tab->data[z];
        for(int r = 0; r < g->rows; r++) {
            for(int c = 0; c < g->cols; c++) {
                if(g->cells[r][c] == '#') active_cells++;
            }
        }
    }
    libere_data(tab);
    return active_cells;
}

int count_vois_4d(DynamicArray* tab_4d, int w, int z, int row, int col) {
    int nb = 0;
    for (int k = 0; k < 80; k++) {
        int nw = w + DIR4D[k][0];
        int nz = z + DIR4D[k][1];
        int nr = row + DIR4D[k][2];
        int nc = col + DIR4D[k][3];
        long long old_w = nw - 1;
        long long old_z = nz - 1;
        int r = nr - 1;
        int c = nc - 1;
        if (old_w >= 0 && old_w < (long long)tab_4d->size) {
            DynamicArray* tab_z = (DynamicArray*)tab_4d->data[old_w];  
            if (old_z >= 0 && old_z < (long long)tab_z->size) {
                Grid* g = (Grid*)tab_z->data[old_z];
                if (grid_in_bounds(g, r, c)) {
                    if (g->cells[r][c] == '#') {
                        nb++;
                    }
                }
            }
        }
    }
    return nb;
}

long life_hypercube(Grid* g, int nb_stage) {
    DynamicArray* tab_4d = dynamic_array_create(10, TYPE_DEFAULT);
    DynamicArray* tab_3d = dynamic_array_create(10, TYPE_DEFAULT);
    dynamic_array_push(tab_3d, g);
    dynamic_array_push(tab_4d, tab_3d);
    for (int stage = 0; stage < nb_stage; stage++) {
        unsigned long long new_size_w = tab_4d->size + 2;
        DynamicArray* tab_4d_temp = dynamic_array_create(new_size_w, TYPE_DEFAULT);
        DynamicArray* tab_3d_temp = (DynamicArray*) tab_4d->data[0];
        Grid* g = (Grid*) tab_3d_temp->data[0];
        int new_rows = g->rows + 2;
        int new_cols = g->cols + 2;
        unsigned long long new_size_z = tab_3d_temp->size + 2;
        for (unsigned long long w = 0; w < new_size_w; w++) {
            DynamicArray* tab_temp = dynamic_array_create(new_size_z, TYPE_DEFAULT); 
            for (unsigned long long z = 0; z < new_size_z; z++) {
                Grid* grid_temp = grid_init('.', new_rows, new_cols);
                for (int row = 0; row < grid_temp->rows; row++) {
                    for (int col = 0; col < grid_temp->cols; col++) {
                        int val = count_vois_4d(tab_4d, w, z, row, col);
                        long long old_w = (long long)w - 1;
                        long long old_z = (long long)z - 1;
                        int old_row = row - 1;
                        int old_col = col - 1;
                        char state = '.';                        
                        if (old_w >= 0 && old_w < (long long)tab_4d->size) {
                            DynamicArray* tab_z = (DynamicArray*)tab_4d->data[old_w];
                            if (old_z >= 0 && old_z < (long long)tab_z->size) {
                                Grid* g = (Grid*)tab_z->data[old_z];
                                if (grid_in_bounds(g, old_row, old_col)) {
                                    state = g->cells[old_row][old_col];
                                }
                            }
                        }     
                        if (state == '#' && (val == 2 || val == 3)) {
                            grid_set(grid_temp, row, col, '#');
                        } else if (state == '.' && val == 3) {
                            grid_set(grid_temp, row, col, '#');
                        } else {
                            grid_set(grid_temp, row, col, '.');
                        }
                    }
                }
                dynamic_array_push(tab_temp, grid_temp);
            }
            dynamic_array_push(tab_4d_temp, tab_temp);
        }     
        libere_data_4d(tab_4d); 
        tab_4d = tab_4d_temp;
    }
    long active_cells = 0;
    for (unsigned long long w = 0; w < tab_4d->size; w++) {
        DynamicArray* tab_z = (DynamicArray*)tab_4d->data[w];
        for (unsigned long long z = 0; z < tab_z->size; z++) {
            Grid* g = (Grid*)tab_z->data[z];
            for (int r = 0; r < g->rows; r++) {
                for (int c = 0; c < g->cols; c++) {
                    if (g->cells[r][c] == '#') active_cells++;
                }
            }
        }
    }
    libere_data_4d(tab_4d);
    return active_cells;
}


void lire_fichier(FILE* fichier) {
    int res1 = 0;
    long long res2 = 0;
    init_dir4d();
    Grid* g = grid_load(fichier);
    Grid* g_temp = grid_copy(g);
    res1 = life_cube(g,6);
    res2 = life_hypercube(g_temp,6);
    printf("P1 : %d\n", res1);
    printf("P2 : %lld\n", res2);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday17.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}