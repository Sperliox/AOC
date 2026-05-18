#include <stdio.h>
#include "../../lib/dynamique_tab.h"
#include <stdlib.h>

int count_nb1(DynamicArray* tab) {
    if (!tab || !tab->data || tab->size == 0) {
        return 0;
    }
    int res = 0;
    for (unsigned long long i = 1; i < tab->size; i++) {
        int a = *(int*)tab->data[i];
        int b = *(int*)tab->data[i-1];
        if (a != b) {
            res++;
        }
    }
    return res;
}

int count_nb2(DynamicArray* tab) {
    if (!tab || !tab->data || tab->size == 0) {
        return 0;
    }

    int res = 0;
    unsigned long long ind = 0;
    int a = *(int*)tab->data[ind];
    while (ind < tab->size && a == 0) {
        ind++;
        a = *(int*)tab->data[ind];
    }

    unsigned long long i = ind;
    while (i < tab->size) {
        unsigned long long count = 1;

        int n = *(int*)tab->data[i];
        i++;
        int val = *(int*)tab->data[i];
        while (i < tab->size && val == n) {
            i++;
            count++;
            if(i < tab->size) {
                val = *(int*)tab->data[i];
            }
            else{
                break;
            }
            
        }

        if (count == ind) {
            res++;
        }
    }
    return res;
}

void lire_fichier(FILE* fichier) {
    if (fichier == NULL) {
        printf("Erreur: fichier NULL\n");
        return;
    }
    int res1 = 0;
    int res2 = 0;
    DynamicArray* tab = dynamic_array_create(50, TYPE_INT);
    if(tab == NULL) {
        return;
    }
    char ligne[50];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (ligne[0] == '\n') {
            dynamic_array_sort(tab);
            res1 += count_nb1(tab);
            res2 += count_nb2(tab);
            dynamic_array_destroy(tab);
            tab = dynamic_array_create(50, TYPE_INT);
            if (tab == NULL) {
                return;
            }   
            continue;
        }
        for (int i = 0; ligne[i] != '\0' && ligne[i] != '\n'; i++) {
            int* ptr_val = malloc(sizeof(int));
            if (ptr_val == NULL) {
                dynamic_array_destroy(tab);
                return;
            }
            *ptr_val = (int)ligne[i];
            dynamic_array_push(tab, ptr_val);
        }
        int* zero = malloc(sizeof(int));
        if (zero == NULL) {
            dynamic_array_destroy(tab);
            return;
        }
        *zero = 0;
        dynamic_array_push(tab, zero);
    }
    dynamic_array_sort(tab);
    res1 += count_nb1(tab);
    res2 += count_nb2(tab);
    dynamic_array_destroy(tab);

    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday6.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}