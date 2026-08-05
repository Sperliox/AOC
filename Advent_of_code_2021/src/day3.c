#include <stdio.h>
#include "../../lib/ldc.h"
#include <stdlib.h>
#include <string.h>

int compter_colonnes(FILE *fichier) {
    int colonnes = 0;
    int c;
    while ((c = fgetc(fichier)) != EOF && c != '\n' && c != '\r') {
        colonnes++;
    }
    rewind(fichier);
    return colonnes;
}

void keep(struct ldc** ll, int ind, char keep_val) {
    if (!ll || !(*ll)) {
        return;
    }
    unsigned int i = 0;
    while (i < ldc_taille(*ll)) {
        if (ldc_taille(*ll) <= 1) {
            break;
        }
        struct ldc* l = ldc_recupere_nieme(*ll, i);
        if (((char*)l->data)[ind] != keep_val) { 
            ldc_supprime(ll, l);
        } else {
            i++;
        }
    }
}

void reduce(struct ldc** ll, int nb_col, int way) {
    int t = ldc_taille(*ll);
    int ind = 0;
    int nb0;
    int nb1;
    while(t > 1) {
        nb0 = 0;
        nb1 = 0;
        for(int i=0;i<t;i++) {
            struct ldc* l = ldc_recupere_nieme(*ll, i);
            if((((char*) l->data)[ind]) - '0' == 1) {
                nb1++;
            }
            else{
                nb0++;
            }
        }
        if(nb1 >= nb0) {
            if(way) {
                keep(ll,ind,'1');
            }
            else {
                keep(ll,ind,'0');
            }
        }
        else {
            if(way) {
                keep(ll,ind,'0');
            }
            else {
                keep(ll,ind,'1');
            }
        }
        t = ldc_taille(*ll);
        ind ++;
        if(ind >= nb_col) {
            break;
        }
    }
}

int convertir_entier(int (*tab)[2], int nb_col) {
    int gamma = 0;
    int beta = 0;
    for(int i=0;i<nb_col;i++) {
        if(tab[i][0]<=tab[i][1]) {
            gamma+=(1<<(nb_col-i-1));
        }
        else {
            beta+=(1<<(nb_col-i-1));
        }
    }
    return gamma*beta;
}

void traiter_fichier(FILE* fichier) {
    char ligne[50];
    int nb_col = compter_colonnes(fichier);
    int (*tab)[2] = calloc(nb_col, sizeof(*tab));
    struct ldc** ll_oxygene = malloc(sizeof(struct ldc*));
    *ll_oxygene = NULL;
    struct ldc** ll_co2 = malloc(sizeof(struct ldc*));
    *ll_co2 = NULL;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\r\n")] = '\0';
        char* ligne_copy = malloc(20*sizeof(char));
        char* ligne_copy2 = malloc(20*sizeof(char));
        strcpy(ligne_copy,ligne);
        strcpy(ligne_copy2,ligne);
        ldc_insere_fin(ll_oxygene, ligne_copy);
        ldc_insere_fin(ll_co2, ligne_copy2);
        for (int i = 0; ligne[i] != '\0'; i++) {
            if (ligne[i] == '0')
                tab[i][0]++;
            else if (ligne[i] == '1')
                tab[i][1]++;
        }
    }
    int n =  convertir_entier(tab,nb_col);
    reduce(ll_oxygene,nb_col,1);
    reduce(ll_co2,nb_col,0);
    long n2 = 0;
    int co2 = 0;
    int o = 0;
    char* l_ox = (char*) ldc_recupere_nieme(*ll_oxygene, 0)->data;
    char* l_co2 = (char*) ldc_recupere_nieme(*ll_co2, 0)->data;

    for(int i=0;i<nb_col;i++) {
        o+= (l_ox[i]-'0')<<(nb_col-i-1);
        co2+= (l_co2[i]-'0')<<(nb_col-i-1);
    }
    n2 = co2 * o;
    ldc_libere(*ll_oxygene);
    ldc_libere(*ll_co2);
    free(ll_oxygene);
    free(ll_co2);
    printf("P1 : %d\n",n);
    printf("P2 : %ld\n",n2);
    free(tab);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday3.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}