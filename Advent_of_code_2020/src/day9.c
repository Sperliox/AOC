#include <stdio.h>
#include "../../lib/dynamique_tab.h"
#include <stdlib.h>

#define PREAMBLE 25

int check_num(DynamicArray* tab, unsigned long long ind, long long val){
    if (!tab || val < 0 || ind > tab->size) {
        return 0;
    }
    for(unsigned long long i = ind - PREAMBLE; i<ind; i++) {
        for(unsigned long long j = i+1; j<ind; j++ ) {
            int a = *(int*)tab->data[i];
            int b = *(int*)tab->data[j];
            if(a+b == val){
                return 1;
            }
        }
    }
    return 0;
}

long long check_data(DynamicArray* tab, unsigned long long* indice) {
    for (unsigned long long ind = PREAMBLE; ind < tab->size; ind++){
        long long val = *(long long*)tab->data[ind];
        if(!check_num(tab,ind,val)){
            *indice = ind;
            return val;
        }
    }
    return -1;
}

long long contagious_set(DynamicArray* tab, unsigned long long ind_min, unsigned long long ind_max) {
    long long min = *(long long*)tab->data[ind_min];
    long long max =  *(long long*)tab->data[ind_min + 1];
    long long temp;
    long long val;
    if(min > max) {
        temp = min;
        min = max;
        max = temp;
    }
    for (unsigned long long i = ind_min + 2; i<ind_max; i++) {
        val = *(long long*) tab->data[i];
        if( val < min){
            min = val;
        }
        if(val > max){
            max = val;
        }
    }
    return min + max;
}

long long find_contagious_set(DynamicArray* tab, unsigned long long indice) {
    long long val = *(long long*)tab->data[indice];
    for(unsigned long long i=0; i<indice; i++) {
        long long sum = *(long long*)tab->data[i];
        for(unsigned long long j = i+1; j<indice; j++) {
            sum += *(long long*)tab->data[j];
            if( sum > val) {
                break;
            }
            if (sum == val) {
                return contagious_set(tab, i, j);
            }
        }
    }
    return -1;
}


void lire_fichier(FILE* fichier) {
    long long res1 = 0;
    int res2 = 0;
    DynamicArray* tab = dynamic_array_create(10,TYPE_LONG_LONG);
    char ligne[50];
    long long val =0;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%lld",&val);
        long long* ptr_val = malloc(sizeof(long long));
            if (ptr_val == NULL) {
                dynamic_array_destroy(tab);
                return;
            }
        *ptr_val = val;
        dynamic_array_push(tab, ptr_val);

    }
    unsigned long long ind;
    res1 = check_data(tab, &ind);
    res2 = find_contagious_set(tab,ind);
    dynamic_array_destroy(tab);
    printf("P1 : %lld\n",res1);
    printf("P2 : %d\n",res2);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday9.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}