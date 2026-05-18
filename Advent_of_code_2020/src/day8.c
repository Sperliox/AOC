#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../lib/dynamique_tab.h"

typedef struct {
    char fct[256];
    int nb;
    int vu;
} Data;

long long parcours(DynamicArray* tab, int* termine) {
    if (!tab || tab->size == 0) {
        *termine = 0;
        return 0;
    }
    for (unsigned long long i = 0; i < tab->size; i++) {
        Data* d = tab->data[i];
        d->vu = 0;
    }
    long long cpt = 0;
    unsigned long long num_inst = 0;
    while (1) {
        if (num_inst == tab->size) {
            *termine = 1;
            return cpt;
        }
        if (num_inst >= tab->size) {
            *termine = 0;
            return 0;
        }
        Data* d = tab->data[num_inst];
        if (d->vu) {
            *termine = 0;
            return cpt;
        }
        d->vu = 1;
        if (!strcmp(d->fct, "acc")) {
            cpt += d->nb;
            num_inst++;
        }
        else if (!strcmp(d->fct, "nop")) {
            num_inst++;
        }   
        else if (!strcmp(d->fct, "jmp")) {
            num_inst += d->nb;
        }
    }
}

void lire_fichier(FILE* fichier) {
    long long res1 = 0;
    long long res2 = 0;
    char ligne[256];
    DynamicArray* tab = dynamic_array_create(10,TYPE_DEFAULT);
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if (ligne[0] == '\0') {
            continue;
        }
        char opp[256] = {0}; 
        int n;
        if (sscanf(ligne, "%255s %d", opp, &n) != 2) {
            continue;
        }
        Data* new = malloc(sizeof(Data));
        if (!new) {
            dynamic_array_destroy(tab);
            return;
        }

        strncpy(new->fct, opp, sizeof(new->fct) - 1);
        new->fct[sizeof(new->fct) - 1] = '\0';
        new->nb = n;
        new->vu = 0;
        dynamic_array_push(tab, new);
    }
    int termine = 0;
    res1 = parcours(tab, &termine);
    for (unsigned long long i = 0; i < tab->size; i++) {

    Data* d = tab->data[i];

    /* On ignore acc */
    if (!strcmp(d->fct, "acc")) {
        continue;
    }

    /* Swap temporaire */
    if (!strcmp(d->fct, "nop")) {
        strcpy(d->fct, "jmp");
    }
    else if (!strcmp(d->fct, "jmp")) {
        strcpy(d->fct, "nop");
    }

    int termine = 0;
    long long test = parcours(tab, &termine);

    if (termine) {
        res2 = test;
        break;
    }

    /* Remise état initial */
    if (!strcmp(d->fct, "nop")) {
        strcpy(d->fct, "jmp");
    }
    else if (!strcmp(d->fct, "jmp")) {
        strcpy(d->fct, "nop");
    }
}
    printf("P1 : %lld\n", res1);
    printf("P2 : %lld\n", res2);
    dynamic_array_destroy(tab);
}

int main(void) {
    FILE *fichier = fopen("entree/docday8.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}