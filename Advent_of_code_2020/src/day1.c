#include <stdio.h>
#include "../../lib/dynamique_tab.h"
#include <stdlib.h>

int calcul1(DynamicArray* tab) {
    for (unsigned long long i = 0; i < tab->size; i++) {
        for (unsigned long long j = i + 1; j < tab->size; j++) {
            int a = *(int*)tab->data[i];
            int b = *(int*)tab->data[j];
            if (a + b == 2020) {
                return a * b;
            }
        }
    }
    return -1;
}

int calcul2(DynamicArray* tab) {
    for (unsigned long long i = 0; i < tab->size; i++) {
        for (unsigned long long j = i + 1; j < tab->size; j++) {
            for (unsigned long long k = j + 1; k < tab->size; k++) {
                int a = *(int*)tab->data[i];
                int b = *(int*)tab->data[j];
                int c = *(int*)tab->data[k];
                if (a + b + c == 2020) {
                    return a * b * c;
                }
            }
        }
    }
    return -1;
}


void lire_fichier(FILE* fichier) {
    DynamicArray* tab = dynamic_array_create(50,TYPE_INT);
    char ligne[10];
    int val;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%d",&val);
        int* ptr_val = malloc(sizeof(int));
            if (ptr_val == NULL) {
                dynamic_array_destroy(tab);
                return;
            }
        *ptr_val = val;
        dynamic_array_push(tab, ptr_val);
    }
    int n1 = calcul1(tab);
    int n2 = calcul2(tab);
    printf("P1 : %d\n",n1);
    printf("P2 : %d\n",n2);
    dynamic_array_destroy(tab);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday1.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}