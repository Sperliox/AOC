#include <stdio.h>
#include "../../lib/dynamique_tab.h"
#include <stdlib.h>


long long calcul(long long val, DynamicArray* tab) {
    int min = -1;
    int ind_min = 0;
    if(!tab || !tab->data) {
        return -1;
    }
    int tps;
    long v;
    for(unsigned long long i=0; i<tab->size; i++) {
        v = (*(long*) tab->data[i]);
        if(v != 0){
            tps = v - (val % v);
            if(min == -1 || tps < min) {
                min = tps;
                ind_min = v;
            }
        }
    }
    return min*ind_min;

}

unsigned long long calcul2(DynamicArray* tab) {
    if(!tab || !tab->data) {
        return 0;
    }
    unsigned long long ind = 100000000000000;
    unsigned long long step = 1;
    for(unsigned long long i = 0; i < tab->size; i++) {
        long v = *(long*)tab->data[i];
        if(v == 0) {
            continue;
        }
        while((ind + i) % v != 0) {
            ind += step;
        }
        step *=v;
    }
    return ind;
}

void lire_fichier(FILE* fichier) {
    long long res1 = 0;
    unsigned long long res2 = 0;
    DynamicArray* tab = dynamic_array_create(10,TYPE_LONG);
    char ligne[500];
    long long val = 0;
    fgets(ligne, sizeof(ligne), fichier);
    sscanf(ligne,"%lld",&val);
    fgets(ligne, sizeof(ligne), fichier);
    char* token = strtok(ligne, ",");
    while (token != NULL) {
        if (token[0] != '\n') {
            long* ptr_val = malloc(sizeof(long));
            if (ptr_val == NULL) {
                dynamic_array_destroy(tab);
                return;
            }
            *ptr_val = token[0] == 'x' ? 0 : atol(token); 
            dynamic_array_push(tab, ptr_val);
        }
        token = strtok(NULL, ",");
    }
    dynamic_array_print(tab);
    res1 = calcul(val,tab);
    res2 = calcul2(tab);
    printf("P1 : %lld\n",res1);
    printf("P2 : %llu\n",res2);
    dynamic_array_destroy(tab);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday13.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}