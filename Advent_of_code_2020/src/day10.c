#include <stdio.h>
#include "../../lib/dynamique_tab.h"
#include <stdlib.h>


int count_jolts(DynamicArray* tab) {
    int nb_1 = 0;
    int nb_3 = 0;
    int val = 0;
    for(unsigned long long i=0; i<tab->size; i++){
        int a = *(int*)tab->data[i];
        if(a == val +1){
            nb_1 ++;
        }
        else{
            nb_3++;
        }
        val = a;
    }
    return nb_1*(nb_3);
}

long long count_arrangement(DynamicArray* tab, unsigned long long ind, long long* mem) {
    if (ind == tab->size - 1)
        return 1;
    if(mem[ind] != -1 ) {
        return mem[ind];
    }
    long long nb = 0;
    int val = *(int*)tab->data[ind];
    for (unsigned long long i = 1; i <= 3; i++) {
        if (ind + i < tab->size) {
            int next = *(int*)tab->data[ind + i];
            if (next - val <= 3) {
                nb += count_arrangement(tab, ind + i,mem);
            }
        }
    }
    mem[ind] = nb;
    return nb;
}

void lire_fichier(FILE* fichier) {
    int res1 = 0;
    long long res2 = 0;
    DynamicArray* tab = dynamic_array_create(10,TYPE_INT);
    char ligne[50];
    long long val =0;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%lld",&val);
        int* ptr_val = malloc(sizeof(int));
            if (ptr_val == NULL) {
                dynamic_array_destroy(tab);
                return;
            }
        *ptr_val = val;
        dynamic_array_push(tab, ptr_val);

    }
    int* ptr_val = malloc(sizeof(int));
    if (ptr_val == NULL) {
        dynamic_array_destroy(tab);
        return;
    }
    *ptr_val = 0;
    dynamic_array_push(tab, ptr_val);
    dynamic_array_sort(tab);
    res1 = count_jolts(tab);
    int* ptr_val2 = malloc(sizeof(int));
    if (ptr_val2 == NULL) {
        dynamic_array_destroy(tab);
        return;
    }
    *ptr_val2 = (*(int*)tab->data[tab->size-1]) +3;
    dynamic_array_push(tab,ptr_val2);
    long long* mem = malloc(tab->size*sizeof(long long));
    for(unsigned long long i=0; i<tab->size; i++){ 
        mem[i] = -1;
    }
    res2 = count_arrangement(tab, 0, mem);
    dynamic_array_destroy(tab);
    free(mem);
    printf("P1 : %d\n",res1);
    printf("P2 : %lld\n",res2);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday10.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}