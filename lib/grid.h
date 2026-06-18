#ifndef GRID_H
#define GRID_H

#include <stdio.h>

typedef struct {
    int rows;
    int cols;
    char** cells;
} Grid;


//cree une grille avec le file f
Grid* grid_load(FILE* f);

//libere la grille
void grid_free(Grid* g);

int grid_in_bounds(Grid* g, int r, int c);

//Recupere l'elemetn d'incice (r,c)
char grid_get(Grid* g, int r, int c);

//Met val a la position (r,c)
void grid_set(Grid* g, int r, int c, char val);

//Fait une deep copy de la grille g
Grid* grid_copy(Grid* g);

//Renvoie 1 si les deux grille sont egale 0 sinon
int grid_equals(Grid* g1, Grid* g2);

static const int DIR4[4][2] = {
    {1, 0},
    {-1, 0},
    {0, 1},
    {0, -1}
};

static const int DIR8[8][2] = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1},
    {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
};


static const int DIR3D[26][3] = {
    {-1,-1,-1}, {-1,-1,0}, {-1,-1,1}, {-1,0,-1}, {-1,0,0}, {-1,0,1}, {-1,1,-1}, {-1,1,0}, {-1,1,1},
    {0,-1,-1},  {0,-1,0},  {0,-1,1},  {0,0,-1},            {0,0,1},  {0,1,-1},  {0,1,0},  {0,1,1},
    {1,-1,-1},  {1,-1,0},  {1,-1,1},  {1,0,-1},  {1,0,0},  {1,0,1},  {1,1,-1},  {1,1,0},  {1,1,1}
};

//Affiche la grille g
void grid_print(Grid *g);

//Cree une grille de taille rows*cols avec le caractere c dans chaque case;
Grid* grid_init(char c, int cols, int rows);

#endif
