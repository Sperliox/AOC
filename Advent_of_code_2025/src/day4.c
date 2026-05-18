#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


int traiter_fichier2(FILE* fichier) {
    char** grille = NULL;
    int nb_lignes = 0;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fichier) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
        grille = realloc(grille, (nb_lignes + 1) * sizeof(char*));
        int len = strlen(buffer) + 1;
        grille[nb_lignes] = malloc(len);
        strcpy(grille[nb_lignes], buffer);
        nb_lignes++;
    }
    int nb_colonnes = strlen(grille[0]);
    int resultat = 0;
    int modif = true;
    while(modif){
        modif = false;
        char grille_temp[nb_lignes][nb_colonnes];
        for (int i = 0; i < nb_lignes; i++) {
            for (int j = 0; j < nb_colonnes; j++) {
                char cell = grille[i][j];
                grille_temp[i][j] = cell;
                int voisin = 0;
                if (i > 0 && grille[i-1][j] == '@'){
                    voisin++;
                } 
                if (i < nb_lignes-1 && grille[i+1][j] == '@'){
                    voisin++;
                }
                if (j > 0 && grille[i][j-1] == '@'){
                    voisin++;
                }
                if (j < nb_colonnes-1 && grille[i][j+1] == '@'){
                    voisin++;
                }
                if (i > 0 && j > 0 && grille[i-1][j-1] == '@'){
                    voisin++;
                }
                if (i > 0 && j < nb_colonnes-1 && grille[i-1][j+1] == '@'){
                    voisin++;
                }
                if (i < nb_lignes-1 && j > 0 && grille[i+1][j-1] == '@'){
                    voisin++;
                }
                if (i < nb_lignes-1 && j < nb_colonnes-1 && grille[i+1][j+1] == '@'){
                    voisin++;
                }
                if (cell == '@' && voisin < 4){
                    resultat++;
                    grille_temp[i][j] = '.';
                    modif = true;
                }
            }
        }
        for(int i=0;i<nb_lignes;i++){
            for(int j=0;j<nb_colonnes;j++){
                grille[i][j] = grille_temp[i][j];
            }
        }
    }
    for (int i = 0; i < nb_lignes; i++)
        free(grille[i]);
    free(grille);
    return resultat;
}


int traiter_fichier1(FILE* fichier) {
    char** grille = NULL;
    int nb_lignes = 0;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fichier) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
        grille = realloc(grille, (nb_lignes + 1) * sizeof(char*));
        int len = strlen(buffer) + 1;
        grille[nb_lignes] = malloc(len);
        strcpy(grille[nb_lignes], buffer);
        nb_lignes++;
    }
    int nb_colonnes = strlen(grille[0]);
    int resultat = 0;
    for (int i = 0; i < nb_lignes; i++) {
        for (int j = 0; j < nb_colonnes; j++) {
            char cell = grille[i][j];
            int voisin = 0;
            if (i > 0 && grille[i-1][j] == '@'){
                voisin++;
            } 
            if (i < nb_lignes-1 && grille[i+1][j] == '@'){
                voisin++;
            }
            if (j > 0 && grille[i][j-1] == '@'){
                voisin++;
            }
            if (j < nb_colonnes-1 && grille[i][j+1] == '@'){
                voisin++;
            }
            if (i > 0 && j > 0 && grille[i-1][j-1] == '@'){
                voisin++;
            }
            if (i > 0 && j < nb_colonnes-1 && grille[i-1][j+1] == '@'){
                voisin++;
            }
            if (i < nb_lignes-1 && j > 0 && grille[i+1][j-1] == '@'){
                voisin++;
            }
            if (i < nb_lignes-1 && j < nb_colonnes-1 && grille[i+1][j+1] == '@'){
                voisin++;
            }
            if (cell == '@' && voisin < 4){
                resultat++;
            }
        }
    }
    for (int i = 0; i < nb_lignes; i++)
        free(grille[i]);
    free(grille);
    return resultat;
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday4.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int res1 = traiter_fichier1(fichier);
    rewind(fichier);
    int res2 = traiter_fichier2(fichier);
    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
    fclose(fichier);
    return 0;
}