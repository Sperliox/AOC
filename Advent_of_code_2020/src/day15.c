#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../lib/dynamique_tab.h"

void lire_fichier(FILE* fichier) {

    long long res1 = 0;
    unsigned long long res2 = 0;
    DynamicArray* seen = dynamic_array_create(100000, TYPE_LONG);
    for (unsigned long long i = 0; i < 30000001; i++) {
        unsigned int* val = malloc(sizeof(unsigned int));
        if (val == NULL) {
            dynamic_array_destroy(seen);
            return;
        }
        *val = 0;
        dynamic_array_push(seen, val);
    }
    char ligne[500];
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        dynamic_array_destroy(seen);
        return;
    }
    char* token = strtok(ligne, ",");
    unsigned int tour = 1;
    long long val = 0;
    while (token != NULL) {
        val = atoll(token);
        *((unsigned int*) seen->data[val]) = tour;
        tour++;
        token = strtok(NULL, ",");
    }
    
    *((unsigned int*) seen->data[val]) = 0;
    while (tour <= 30000000) {
        unsigned int last = *((unsigned int*) seen->data[val]);
        *((unsigned int*) seen->data[val]) = tour - 1;
        if (last == 0) {
            val = 0;
        }
        else {
            val = (tour - 1) - last;
        }
        if (tour == 2020) {
            res1 = val;
        }
        tour++;
    }
    res2 = val;
    printf("P1 : %lld\n", res1);
    printf("P2 : %llu\n", res2);
    dynamic_array_destroy(seen);
}

int main(void) {
    FILE* fichier = fopen("entree/docday15.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}