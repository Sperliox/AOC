#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../../lib/dico.h"



Dict* lire_fichier(FILE* fichier) {
    Dict* dico = create_dico(TYPE_INT,TYPE_INT);
    char ligne[500];
    int val;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne, "%d", &val);
        void* nb = get_value(dico, &val);
        if( nb == NULL) {
            long long* ptr_val = malloc(sizeof(long long));
            *ptr_val = 1;
            long long* ptr_val2 = malloc(sizeof(long long));
            *ptr_val2 = val;
            add_values(dico, ptr_val2, ptr_val);
        }
        else {
            int* count = (int*) nb;
            *count = *count +1;
        }
    }

    return dico;
}


int traiter_fichier1(FILE* fichier) {
    int res = 1;
    Dict* dico = lire_fichier(fichier);
    int max1 = 0;
    int max1_ind = -1;
    int max2 = 0;
    int max2_ind = -1;
    int max3 = 0;
    int max3_ind = -1;
    for (unsigned int i=0; i<dico->values->size; i++) {
        int val =*(int*)dico->values->data[i];
        if(max1<val) {
            max3 = max2;
            max2 = max1;
            max3_ind = max2_ind;
            max2_ind = max1_ind;
            max1 = val;
            max1_ind = i;
            continue;
        }
        if(max2<val) {
            max3 = max2;
            max2 = val;
            max3_ind = max2_ind;
            max2_ind = i;
            continue;
        }
        if(max3<val) {
            max3 = val;
            max3_ind = i;
            continue;
        }
    }
    res = *(int*)dico->keys->data[max1_ind]* *(int*)dico->keys->data[max2_ind]* *(int*)dico->keys->data[max3_ind];
    destruct_dico(dico);
    return res;
}

int traiter_fichier2(FILE* fichier) {
    int res = 1;
    Dict* dico = lire_fichier(fichier);
    int min1 = 0;
    int min1_ind = -1;
    int min2 = 0;
    int min2_ind = -1;
    int min3 = 0;
    int min3_ind = -1;
    for (unsigned int i=0; i<dico->values->size; i++) {
        int val =*(int*)dico->values->data[i];
        if(min1 == 0 || min1 > val) {
            min3 = min2;
            min2 = min1;
            min3_ind = min2_ind;
            min2_ind = min1_ind;
            min1 = val;
            min1_ind = i;
            continue;
        }
        if(min2 == 0 || min2 > val) {
            min3 = min2;
            min2 = val;
            min3_ind = min2_ind;
            min2_ind = i;
            continue;
        }
        if(min3 ==0 || min3 > val) {
            min3 = val;
            min3_ind = i;
            continue;
        }
    }
    res = *(int*)dico->keys->data[min1_ind]* *(int*)dico->keys->data[min2_ind]* *(int*)dico->keys->data[min3_ind];
    destruct_dico(dico);
    return res;
}



int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday1.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int res1 = traiter_fichier1(fichier);
    printf("P1 : %d\n",res1);
    rewind(fichier);
    int res2 = traiter_fichier2(fichier);
    printf("P2 : %d\n",res2);
    fclose(fichier);
    return 0;
}