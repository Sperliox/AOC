#include <stdio.h>
#include <string.h>

typedef struct {
    int x;
    int y;
} Points;

typedef struct {
    int taille;
    Points lst_n[1000];
} lst_N;

int appartenance(Points p, lst_N lst_n) {
    for (int i = 0; i < lst_n.taille; i++) {
        if (lst_n.lst_n[i].x == p.x && lst_n.lst_n[i].y == p.y) {
            return 0;
        }
    }
    return 1;
}

int parcous_rec2(char   grid[60][60], int height, Points p) {
    if (height == 9) {
        return 1;
    }
    int nb = 0;
    if (p.x - 1 >= 0 && grid[p.x - 1][p.y] == height + 1 + '0') {
        Points n_p = {.x = p.x - 1, .y = p.y};
        nb += parcous_rec2(grid, height + 1, n_p);
    }
    if (p.x + 1 < 60 && grid[p.x + 1][p.y] == height + 1 + '0') {
        Points n_p = {.x = p.x + 1, .y = p.y};
        nb += parcous_rec2(grid, height + 1, n_p);
    }
    if (p.y - 1 >= 0 && grid[p.x][p.y - 1] == height + 1 + '0') {
        Points n_p = {.x = p.x, .y = p.y - 1};
        nb += parcous_rec2(grid, height + 1, n_p);
    }
    if (p.y + 1 < 60 && grid[p.x][p.y + 1] == height + 1 + '0') {
        Points n_p = {.x = p.x, .y = p.y + 1};
        nb += parcous_rec2(grid, height + 1, n_p);
    }
    return nb;
}

int parcours2(Points lst_z[], char grid[60][60], int taille_lst_z) {
    int nb = 0;
    for (int i = 0; i < taille_lst_z; i++) {
        nb += parcous_rec2(grid, 0, lst_z[i]);
    }
    return nb;
}

lst_N parcous_rec(char grid[60][60], int height, Points p, lst_N lst_n) {
    if (height == 9 && appartenance(p, lst_n) == 1) {
        lst_n.lst_n[lst_n.taille] = p;
        lst_n.taille++;
        return lst_n;
    }
    if (p.x - 1 >= 0 && grid[p.x - 1][p.y] == height + 1 + '0') {
        Points n_p = {.x = p.x - 1, .y = p.y};
        lst_n = parcous_rec(grid, height + 1, n_p, lst_n);
    }
    if (p.x + 1 < 60 && grid[p.x + 1][p.y] == height + 1 + '0') {
        Points n_p = {.x = p.x + 1, .y = p.y};
        lst_n = parcous_rec(grid, height + 1, n_p, lst_n);
    }
    if (p.y - 1 >= 0 && grid[p.x][p.y - 1] == height + 1 + '0') {
        Points n_p = {.x = p.x, .y = p.y - 1};
        lst_n = parcous_rec(grid, height + 1, n_p, lst_n);
    }
    if (p.y + 1 < 60 && grid[p.x][p.y + 1] == height + 1 + '0') {
        Points n_p = {.x = p.x, .y = p.y + 1};
        lst_n = parcous_rec(grid, height + 1, n_p, lst_n);
    }
    return lst_n;
}

int parcours(Points lst_z[], char grid[60][60], int taille_lst_z) {
    int nb = 0;
    for (int i = 0; i < taille_lst_z; i++) {
        lst_N lst_n = {.taille = 0};
        lst_n = parcous_rec(grid, 0, lst_z[i], lst_n);
        nb += lst_n.taille;
    }
    return nb;
}
void traiter_fichier(FILE* fichier, int resultats[2]) {
    Points lst_z[300];
    int taille_lst_z = 0;
    char grid[60][60] = {{'\0'}};
    int i = 0;
    char ligne[100];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        for (int j = 0; ligne[j] != '\0' && j < 60; j++) {
            if (ligne[j] == '\n' || ligne[j] == '\r') continue;
            grid[i][j] = ligne[j];
            if (ligne[j] == '0') {
                lst_z[taille_lst_z].x = i;
                lst_z[taille_lst_z].y = j;
                taille_lst_z++;
            }
        }
        i++;
    }
    resultats[0] = parcours(lst_z, grid, taille_lst_z);
    resultats[1] = parcours2(lst_z, grid, taille_lst_z);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday10.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int resultats[2];
    traiter_fichier(fichier, resultats);
    printf("P1 : %d\nP2 : %d\n", resultats[0], resultats[1]);

    fclose(fichier);
    return 0;
}