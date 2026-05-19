#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

bool est_secu(int niveaux[], int nb_niveaux) {
    bool incr = true;
    if (nb_niveaux > 1) {
        incr = (niveaux[1] > niveaux[0]);
    }
    for (int i = 0; i < nb_niveaux - 1; i++) {
        int diff = niveaux[i + 1] - niveaux[i];
        if (abs(diff) < 1 || abs(diff) > 3 || (incr && diff <= 0) || (!incr && diff >= 0)) {
            return false;
        }
    }
    return true;
}

bool pas_secu(int niveaux[], int nb_niveaux) {
    for (int i = 0; i < nb_niveaux; i++) {
        int niveaux_modifies[50];
        int ind = 0;
        for (int j = 0; j < nb_niveaux; j++) {
            if (j != i) {
                niveaux_modifies[ind] = niveaux[j];
                ind++;
            }
        }
        if (est_secu(niveaux_modifies, nb_niveaux - 1)) {
            return true;
        }
    }
    return false;
}

int traiter_fichier2(FILE* fichier) {
    int nb = 0;
    char ligne[100];
    int niveaux[50];
    int nb_niveaux;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        nb_niveaux = 0;
        char *token = strtok(ligne, " ");
        while (token != NULL && nb_niveaux < 50) {
            niveaux[nb_niveaux] = atoi(token);
            nb_niveaux++;
            token = strtok(NULL, " ");
        }
        if (nb_niveaux < 2) {
            continue;
        }

        if (est_secu(niveaux, nb_niveaux) || pas_secu(niveaux, nb_niveaux)) {
            nb++;
        }
    }
    return nb;
}

int traiter_fichier(FILE* fichier) {
    int nb = 0;
    char ligne[100];
    int niveaux[100];
    int nb_niveaux;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        nb_niveaux = 0;
        char *token = strtok(ligne, " ");
        while (token != NULL && nb_niveaux < 100) {
            niveaux[nb_niveaux++] = atoi(token);
            token = strtok(NULL, " ");
        }
        if (nb_niveaux < 2) {
            continue; 
        }
        if (est_secu(niveaux, nb_niveaux)){
            nb++;
        }
    
    }
    return nb;
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday2.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int res1 = traiter_fichier(fichier);
    rewind(fichier);
    int res2 = traiter_fichier2(fichier);
    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
    fclose(fichier);
    return 0;
}