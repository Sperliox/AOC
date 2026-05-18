#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "math.h"

int generateAndTest(unsigned long long *tab, int length, unsigned long long n, int index, unsigned long long somme_actuelle,bool concat) {
    if (somme_actuelle > n) {
        return 0;
    }
    if (index == length) {
        return (somme_actuelle == n) ? 1 : 0;
    }
    if (generateAndTest(tab, length, n, index + 1, somme_actuelle * tab[index], concat)) return 1;
    if (generateAndTest(tab, length, n, index + 1, somme_actuelle + tab[index], concat)) return 1;
    if (concat) {
        int power_of_ten = (int)pow(10, (int)log10(tab[index]) + 1);
        if(generateAndTest(tab, length, n, index + 1, somme_actuelle * power_of_ten + tab[index], concat)) return 1;
    }
    return 0;
}

unsigned long long traiter_fichier(FILE* fichier,bool concat) {
    unsigned long long nb = 0;
    char ligne[500];
    unsigned long long values[20];
    int taille;

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        unsigned long long n;
        taille = 0;
        char *colon = strchr(ligne, ':');
        if (colon == NULL) continue;

        if (sscanf(ligne, "%llu", &n) != 1) continue;

        char *ptr = colon + 1;
        int offset;
        while (taille < 20 && sscanf(ptr, " %llu%n", &values[taille], &offset) == 1) {
            taille++;
            ptr += offset;
        }

        if (taille > 0) {
            int result = generateAndTest(values, taille, n, 1, values[0], concat);
            if (result == 1) {
                nb += n;
            }
        }
    }
    return nb;
}

int main(void) {
    FILE *fichier = fopen("entree/docday7.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    unsigned long long nb1 = traiter_fichier(fichier,false);
    fclose(fichier);
    fichier = fopen("entree/docday7.txt", "r");
    unsigned long long nb2 = traiter_fichier(fichier,true);
    printf("P1 :  %llu ; P2 : %llu\n", nb1,nb2);
    fclose(fichier);
    return 0;
}