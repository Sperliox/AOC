#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>


long maxLigne2(const char ligne[]) {
    int values[500];
    int nb_values = 0;
    for (int i = 0; i < 500 && ligne[i] != '\0' && ligne[i] != '0'; i++) {
        if (isdigit((unsigned char)ligne[i])) {
            values[nb_values++] = ligne[i] - '0';
        }
    }
    int result[12];
    int debut = 0;
    for(int i=0;i<12;i++){
        int maxi =-1;
        int pos_maxi = -1;
        for (int j = debut; j <= nb_values-(12-i); j++) {
            if (values[j] > maxi) {
                pos_maxi =j;
                maxi = values[j];
            }
        }
        result[i] = maxi;
        debut = pos_maxi+1;
    }
    long long max = 0;
    for (int i = 0; i < 12; i++) {
        max = max * 10 + result[i];
    }

    return max;
}



long maxLigne1(const char ligne[]) {
    int values[500];
    int nb_values = 0;
    for (int i = 0; i < 500 && ligne[i] != '\0' && ligne[i] != '0'; i++) {
        if (isdigit((unsigned char)ligne[i])) {
            values[nb_values++] = ligne[i] - '0';
        }
    }
    long max = -1;
    int max_u = -1;
    for (int i = nb_values - 1; i >= 0; i--) {
        if (max_u != -1) {
            int val = 10*values[i] + max_u;
            if (val > max) {
                max = val;
            }
        }
        if (values[i] > max_u) {
            max_u = values[i];
        }
    }

    return max;
}


long traiter_fichier(FILE* fichier,long (*maxLigne)(const char *)) {
    long nb = 0;
    char ligne[500];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        nb+=maxLigne(ligne);
    }
    return nb;
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday3.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    long res1 = traiter_fichier(fichier, maxLigne1);
    rewind(fichier);
    long res2 = traiter_fichier(fichier, maxLigne2);
    printf("P1 : %ld\n", res1);
    printf("P2 : %ld\n", res2);
    fclose(fichier);
    return 0;
}