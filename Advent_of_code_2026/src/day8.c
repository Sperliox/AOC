#include <stdio.h>
#include <string.h>
#include <math.h>

void calculer_psw(char key[50], int length, unsigned long long start) {
    unsigned long long taille = 0;
    while(key[taille++] != '\0'){}
    taille--;
    for(unsigned long long i=start; i<length+start; i++) {
        unsigned long long j=i;
        while(j>taille) {
            unsigned long n = (int)(-1+ (1+sqrt(-1+8*(j-taille)))/2) +1 ;
            int ind = taille + n*(n+1)/2 - j+1;
            j = (n-1) + ind;
        }
        printf("%c", key[j-1]);
    }
    printf("\n");
}


void traiter_fichier(FILE* fichier) {
    char ligne[100];
    int start;
    int length;
    char key[50];
    if (fgets(ligne, sizeof(ligne), fichier) == NULL || sscanf(ligne, "Seed: %49s", key) != 1) {
        return;
    }
    if (fgets(ligne, sizeof(ligne), fichier) == NULL || sscanf(ligne, "Password start: %d", &start) != 1) {
        return;
    }
    if (fgets(ligne, sizeof(ligne), fichier) == NULL || sscanf(ligne, "Password length: %d", &length) != 1) {
        return;
    }
    printf("P1 : ");
    calculer_psw(key,length,start);
    printf("P2 : ");
    calculer_psw(key,length,start+100000000000000);


}

int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday8.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}