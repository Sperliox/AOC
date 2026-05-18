#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int x;
    int y;
} Points;

typedef struct {
    char frequence;
    Points tab_point[50];
    int taille;
} Nodes;

typedef struct {
    Points tab_point[1000];
    int taille;
} OccupedPoints;

Nodes* ajouter_freq(Nodes tab_freq[], char c, int* taille, Points p) {
    for (int i = 0; i < *taille; i++) {
        if (tab_freq[i].frequence == c) {
            if (tab_freq[i].taille < 200) {
                tab_freq[i].tab_point[tab_freq[i].taille] = p;
                tab_freq[i].taille++;
            }
            return tab_freq;
        }
    }
    tab_freq[*taille].taille = 1;
    tab_freq[*taille].frequence = c;
    tab_freq[*taille].tab_point[0] = p;
    (*taille)++;
    return tab_freq;
}

int is_point_occupied(OccupedPoints* occupied, Points p) {
    for (int i = 0; i < occupied->taille; i++) {
        if (occupied->tab_point[i].x == p.x && occupied->tab_point[i].y == p.y) {
            return 1; 
        }
    }
    return 0; 
}

void add_occupied_point(OccupedPoints* occupied,Points p) {
    if (occupied->taille < 1000) {
        occupied->tab_point[occupied->taille] = p;
        occupied->taille++;
    }
}

int cpt_antennes2(Nodes tab_freq[], int taille) {
    int nb = 0;
    int d_x, d_y;
    int l;
    OccupedPoints occupied = {.taille = 0};
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < tab_freq[i].taille; j++) {
            for (int k = j + 1; k < tab_freq[i].taille; k++) {
                d_x = tab_freq[i].tab_point[k].x - tab_freq[i].tab_point[j].x;
                d_y = tab_freq[i].tab_point[k].y - tab_freq[i].tab_point[j].y;
                l=0;
                while (tab_freq[i].tab_point[j].x - l*d_x >= 0 && tab_freq[i].tab_point[j].x - l*d_x < 50 &&
                    tab_freq[i].tab_point[j].y - l*d_y >= 0 && tab_freq[i].tab_point[j].y - l*d_y < 50 ) {
                    Points new_point = {.x = tab_freq[i].tab_point[j].x - l*d_x, .y = tab_freq[i].tab_point[j].y - l*d_y};
                    if (!is_point_occupied(&occupied, new_point)) {
                        nb++;
                        add_occupied_point(&occupied, new_point);
                    }
                    l++;
                }
                l=0;
                while (tab_freq[i].tab_point[k].x + l*d_x >= 0 && tab_freq[i].tab_point[k].x + l*d_x < 50 &&
                    tab_freq[i].tab_point[k].y + l*d_y >= 0 && tab_freq[i].tab_point[k].y + l*d_y < 50) {
                    Points new_point = {.x = tab_freq[i].tab_point[k].x + l*d_x, .y = tab_freq[i].tab_point[k].y + l*d_y};
                    if (!is_point_occupied(&occupied, new_point)) {
                        nb++;
                        add_occupied_point(&occupied, new_point);
                    }
                    l++;
                }
            }
        }
    }
    return nb;
}

int cpt_antennes(Nodes tab_freq[], int taille) {
    int nb=0;
    int d_x,d_y;
    OccupedPoints occupied= {.taille =0};
    for (int i = 0; i < taille; i++) {
        for (int j=0; j <tab_freq[i].taille; j++) {
            for (int k=j+1; k < tab_freq[i].taille; k++) {
                d_x = tab_freq[i].tab_point[k].x - tab_freq[i].tab_point[j].x;
                d_y = tab_freq[i].tab_point[k].y - tab_freq[i].tab_point[j].y;
                if (tab_freq[i].tab_point[j].x-d_x >= 0 && tab_freq[i].tab_point[j].x-d_x < 50 &&
                    tab_freq[i].tab_point[j].y-d_y >= 0 && tab_freq[i].tab_point[j].y-d_y < 50 ) {
                    Points new_point = {.x = tab_freq[i].tab_point[j].x-d_x,.y = tab_freq[i].tab_point[j].y-d_y};
                    if (!is_point_occupied(&occupied, new_point)) {
                        nb++;
                        add_occupied_point(&occupied, new_point);
                    }
                }
                if (tab_freq[i].tab_point[k].x+d_x >= 0 && tab_freq[i].tab_point[k].x+d_x < 50 &&
                    tab_freq[i].tab_point[k].y+d_y >= 0 && tab_freq[i].tab_point[k].y+d_y < 50) {
                    Points new_point = {.x = tab_freq[i].tab_point[k].x+d_x, .y = tab_freq[i].tab_point[k].y+d_y};
                    if (!is_point_occupied(&occupied, new_point)) {
                        nb++;
                        add_occupied_point(&occupied, new_point);
                    }
                }
            }
        }
    }
    return nb;
}

int traiter_fichier(FILE* fichier) {
    int nb = 0;
    char grille[50][55] = {0};
    int ligne = 0;
    Nodes tab_freq[200] = {0};
    int taille = 0;

    while (fgets(grille[ligne], sizeof(grille[ligne]), fichier) != NULL) {
        grille[ligne][strcspn(grille[ligne], "\n")] = '\0';
        int i = 0;
        while (grille[ligne][i] != '\0') {
            if (grille[ligne][i] != '.') {
                Points p = {.x = ligne, .y = i};
                ajouter_freq(tab_freq, grille[ligne][i], &taille, p);
            }
            i++;
        }
        ligne++;
    }
    nb = cpt_antennes2(tab_freq, taille);
    int nb2 = cpt_antennes(tab_freq,taille);
    printf("P1:%d\n",nb2);
    return nb;
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday8.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int nb = traiter_fichier(fichier);
    if (nb >= 0) {
        printf("P2:%d\n", nb);
    }
    fclose(fichier);
    return 0;
}
