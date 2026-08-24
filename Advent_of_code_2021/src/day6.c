#include <stdio.h>
#include <stdlib.h>
#include "../../lib/dynamique_tab.h"


typedef struct {
    unsigned long long nb;
    int timer;
}Data ;

void fusion(DynamicArray* tab) {
    long long cpt_val[9] = {0,0,0,0,0,0,0,0,0};
    while (tab->size !=0) {
        Data* d_curr = dynamic_array_pop(tab);
        cpt_val[d_curr->timer]+= d_curr->nb;
        free(d_curr);
    }
    for(int i=0; i<9; i++) {
        if(cpt_val[i] != 0) {
            Data* d = malloc(sizeof(Data));
            d->nb = cpt_val[i];
            d->timer = i;
            dynamic_array_push(tab,d);
        }
    }
}

void generation(DynamicArray* tab, int nb_gen) {
    for(int i=0; i<nb_gen; i++) {
        for(unsigned int j=0; j<tab->size; j++) {
            Data* d_curr = tab->data[j];
            if(d_curr->timer == 0) {
                d_curr->timer = 6;
                Data* new_d = malloc(sizeof(Data));
                new_d->timer = 9;
                new_d->nb = d_curr->nb;
                dynamic_array_push(tab, new_d);
            }
            else {
                d_curr->timer--;
            }
        }
        if(!((i+1)%10)) {
            fusion(tab);
        }
    }
}


void affiche_tab(DynamicArray* tab) {
    for(unsigned int j=0; j<tab->size; j++) {
        Data* d_curr = tab->data[j];
        printf("t : %d , nb : %llu\n",d_curr->timer,d_curr->nb);
    }
}

unsigned long long count(DynamicArray* tab) {
    unsigned long long n  = 0;
    for(unsigned int j=0; j<tab->size; j++) {
            Data* d_curr = tab->data[j];
            n+=d_curr->nb;
    }
    return n;
}

void traiter_fichier(FILE* fichier) {
    DynamicArray* tab = dynamic_array_create(10, TYPE_DEFAULT);
    char ligne[800];
    int cpt_val[6] = {0,0,0,0,0,0};
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        char* token = strtok(ligne, ",");
        while(token !=NULL) {
            int nb;
            nb = atoll(token);
            cpt_val[nb]++;
            token = strtok(NULL, ",");
        }
    }
    for(int i=0; i<6; i++) {
        if(cpt_val[i] != 0) {
            Data* d = malloc(sizeof(Data));
            d->nb = cpt_val[i];
            d->timer = i;
            dynamic_array_push(tab,d);
        }
    }
    generation(tab, 80);
    unsigned long long n1 = count(tab);
    fusion(tab);
    printf("P1: %llu\n",n1);
    generation(tab, 256-80);
    fusion(tab);
    unsigned long long n2 = count(tab);
    printf("P2: %llu\n",n2);
    dynamic_array_destroy(tab);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday6.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}