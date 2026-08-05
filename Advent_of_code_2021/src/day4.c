#include <stdlib.h>
#include <stdio.h>
#include "../../lib/dynamique_tab.h"

typedef struct{
    int data[5][5];
    int score;
    int coup_win;
}Data;

int verifier_bingo(int data[5][5],int i,int j) {
    int good = 1;
    for(int k=0; k<5; k++) {
        if(data[i][k] != -1) {
            good = 0;
            break;
        }
    }
    if(good) {
        return 1;
    }
    good = 1;
    for(int k =0; k<5; k++) {
        if(data[k][j] != -1) {
            good = 0;
            break;
        }
    }
    return good;
}

int calculer_somme(int data[5][5]) {
    int sum = 0;
    for(int i=0; i<5 ;i++) {
        for(int j=0; j<5; j++) {
            sum += (data[i][j] != -1) ? data[i][j] : 0;
        }
    }
    return sum;
}


void traiter_grille(Data* d, DynamicArray* tab_num) {
    if(!d || !tab_num) {
        return;
    }
    for(unsigned int k = 0; k<tab_num->size;k++) {
        int n = *(int*) tab_num->data[k];
        for(int i=0;i<5;i++) {
            for(int j=0; j<5; j++) {
                if(d->data[i][j] == n) {
                    d->data[i][j] = -1;
                    if(verifier_bingo(d->data, i, j)) {
                        d->coup_win = k;
                        d->score = n* calculer_somme(d->data);
                        return;
                    }
                }
            }
        }
    }
}

void traiter_fichier(FILE* fichier) {
    char ligne[500];
    int fst = 1;
    int nb_ligne = 0;
    int num_tab = 0;
    Data* d_courant = NULL;
    DynamicArray* tab_num = dynamic_array_create(10, TYPE_INT);
    DynamicArray* tab_data = dynamic_array_create(10, TYPE_DEFAULT);
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (ligne[0] == '\n' || ligne[0] == '\0') {
            continue;
        }
        if(fst) {
            fst = 0;
            char* token = strtok(ligne, ",");
            while(token !=NULL) {
                int nb;
                nb = atoll(token);
                int* ptr_val = malloc(sizeof(int));
                if (ptr_val == NULL) {
                    dynamic_array_destroy(tab_num);
                    return;
                }
                *ptr_val = nb;
                dynamic_array_push(tab_num, ptr_val);
                token = strtok(NULL, ",");
            }
            continue;
        }
        if (nb_ligne == 0) {
            d_courant = calloc(1, sizeof(Data));
            dynamic_array_push(tab_data, d_courant);
        }
        Data* d = (Data*) tab_data->data[num_tab];
        int nb_val = sscanf(ligne,"%d %d %d %d %d",
            &d->data[nb_ligne][0],&d->data[nb_ligne][1],&d->data[nb_ligne][2],&d->data[nb_ligne][3],&d->data[nb_ligne][4]);
        if(nb_val != 5) {
            dynamic_array_destroy(tab_data);
            dynamic_array_destroy(tab_num);
            return;
        }
        nb_ligne++;
        if(nb_ligne == 5) {
            nb_ligne = 0;
            num_tab++;
        }
    }
    dynamic_array_print(tab_num);
    int min = -1;
    int s_min = 0;
    int max = -1;
    int s_max = 0;
    for(unsigned int i = 0; i<tab_data->size;i++ ) {
        d_courant = (Data*) tab_data->data[i];
        traiter_grille(d_courant, tab_num);
        printf("score : %d, coup : %d\n",d_courant->score,d_courant->coup_win);
        if(min == -1 || d_courant->coup_win < min) {
            s_min = d_courant->score;
            min = d_courant->coup_win;
        }
        if(max == -1 || d_courant->coup_win > max) {
            s_max = d_courant->score;
            max = d_courant->coup_win;
        }
    }
    printf("P1 : %d\n",s_min);
    printf("P2 : %d\n",s_max);
    dynamic_array_destroy(tab_data);
    dynamic_array_destroy(tab_num);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday4.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}