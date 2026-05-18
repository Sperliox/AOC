#include <stdio.h>
#include "../../lib/dynamique_tab.h"
#include <stdlib.h>


int check_missing(DynamicArray* tab) {
    dynamic_array_sort(tab);
    for(long long unsigned int i=0; i<tab->size-1; i++){
        int a = *(int*)tab->data[i];
        int b = *(int*)tab->data[i+1];
        if(a != b - 1){
            return a+1;
        }
    }
    return -1;
}

void lire_fichier(FILE* fichier) {
    int res1 = 0;
    int res2 = 0;
    DynamicArray* tab = dynamic_array_create(10,TYPE_INT);
    char ligne[50];
    int nb_seat;
    int n;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        int max_c = 127;
        int min_c = 0;
        int min_r = 0;
        int max_r = 7;
        for(int i=0 ; i < 7; i++) {
            nb_seat = max_c-min_c +1;
            if(ligne[i] == 'F'){
                max_c -= nb_seat/2;
            }
            if(ligne[i] == 'B'){
                min_c += nb_seat/2;
            }
        }
        for(int i=0 ; i < 3; i++) {
            nb_seat = max_r-min_r +1;
            if(ligne[i+7] == 'L'){
                max_r -= nb_seat/2;
            }
            if(ligne[i+7] == 'R'){
                min_r += nb_seat/2;
            }
        }
        n = min_c * 8 + min_r;
        int* ptr_val = malloc(sizeof(int));
            if (ptr_val == NULL) {
                dynamic_array_destroy(tab);
                return;
            }
        *ptr_val = n;
        dynamic_array_push(tab, ptr_val);
        if(n > res1) {
            res1 = n;
        }
    }
    res2 = check_missing(tab);
    dynamic_array_destroy(tab);
    printf("P1 : %d\n",res1);
    printf("P2 : %d\n",res2);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday5.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}