#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../lib/dynamique_tab.h"

long calcul_dist(DynamicArray* tab,int n) {
    long sum = 0;
    for(unsigned int i=0; i<tab->size; i++) {
        int x =*(int*)tab->data[i];
        sum+=abs(x-n);
    }
    return sum;
}

long long calcul_cout(DynamicArray* tab, long long n) {
    long long sum = 0;

    for (unsigned int i = 0; i < tab->size; i++) {
        long long x = *(int*)tab->data[i];
        long long d = llabs(x - n);

        sum += d * (d + 1) / 2;
    }

    return sum;
}

long long trouver_n_optimal(DynamicArray* tab) {
    long long min = *(int*)tab->data[0];
    long long max = min;
    for (unsigned int i = 1; i < tab->size; i++) {
        long long x = *(int*)tab->data[i];
        if (x < min)
            min = x;
        if (x > max)
            max = x;
    }
    while (min < max) {
        long long milieu = min + (max - min) / 2;
        long long cout_milieu = calcul_cout(tab, milieu);
        long long cout_suivant = calcul_cout(tab, milieu + 1);
        if (cout_suivant < cout_milieu)
            min = milieu + 1;
        else
            max = milieu;
    }
    return min;
}

void traiter_fichier(FILE* fichier) {
    DynamicArray* tab = dynamic_array_create(10, TYPE_INT);
    char ligne[10000];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        char* token = strtok(ligne, ",");
        while(token !=NULL) {
                int nb;
                nb = atoll(token);
                int* ptr_val = malloc(sizeof(int));
                if (ptr_val == NULL) {
                    dynamic_array_destroy(tab);
                    return;
                }
                *ptr_val = nb;
                dynamic_array_push(tab, ptr_val);
                token = strtok(NULL, ",");
            }
    }
    dynamic_array_sort(tab);
    int size = tab->size;
    int med = *(int*)tab->data[size / 2];
    long n1 = calcul_dist(tab,med);
    printf("P1 : %ld\n",n1);
    long long n2 = trouver_n_optimal(tab);
    long long p2 = calcul_cout(tab, n2);
    printf("P2 : %lld\n", p2);
    dynamic_array_destroy(tab); 
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday7.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}