#include <stdio.h>
#include <string.h>

int calule_score(char opp, char pl) {
    int score = 0;
    if (opp == 'A' && pl == 'Y') {
        score = 8;
    }
    if (opp == 'A' && pl == 'X') {
        score = 4;
    }
    if (opp == 'A' && pl == 'Z') {
        score = 3;
    }
    if (opp == 'B' && pl == 'X') {
        score = 1;
    }
    if (opp == 'B' && pl == 'Y') {
        score = 5;
    }
    if (opp == 'B' && pl == 'Z') {
        score = 9;
    }
    if (opp == 'C' && pl == 'X') {
        score = 7;
    }
    if (opp == 'C' && pl == 'Y') {
        score = 2;
    }
    if (opp == 'C' && pl == 'Z') {
        score = 6;
    }
    return score;
}

int calule_score2(char opp, char pl) {
    int score = 0;
    if (opp == 'A' && pl == 'Y') {
        score = 4;
    }
    if (opp == 'A' && pl == 'X') {
        score = 3;
    }
    if (opp == 'A' && pl == 'Z') {
        score = 8;
    }
    if (opp == 'B' && pl == 'X') {
        score = 1;
    }
    if (opp == 'B' && pl == 'Y') {
        score = 5;
    }
    if (opp == 'B' && pl == 'Z') {
        score = 9;
    }
    if (opp == 'C' && pl == 'X') {
        score = 2;
    }
    if (opp == 'C' && pl == 'Y') {
        score = 6;
    }
    if (opp == 'C' && pl == 'Z') {
        score = 7;
    }
    return score;
}

void traiter_fichier(FILE* fichier) {
    int nb1 = 0;
    int nb2 = 0;
    char ligne[100];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        // Enlever le retour à la ligne si présent
        ligne[strcspn(ligne, "\n")] = 0;
        
        // Vérifier que la ligne est suffisamment longue pour être traitée
        if (strlen(ligne) >= 3) {
            nb1 += calule_score(ligne[0], ligne[2]);
            nb2 += calule_score2(ligne[0], ligne[2]);
        }
    }
    printf("P1 : %d\n",nb1);
    printf("P2 : %d\n",nb2);


}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday2.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}
