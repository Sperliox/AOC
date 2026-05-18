#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

unsigned long long calcul_sum(int* tab, unsigned long long size){
    unsigned long long res = 0;
    for(unsigned long long  i=0; i<size; i++) {
        if(tab[i] > 0) {
            res+= tab[i]*i;
        }
    }
    return res;
}

int* create_tab(int nb_tab[], int taille, unsigned long long* size) {
    *size = 0;
    for (int i = 0; i < taille; i++) {
        *size += nb_tab[i];
    }

    int* tab_complet = (int*)malloc((*size) * sizeof(int));
    if (tab_complet == NULL) {
        return NULL;
    }
    unsigned long long pos = 0;
    for (int i = 0; i < taille; i++) {
        int value = (i % 2 == 0) ? (i / 2) : -1;
        for (int j = 0; j < nb_tab[i]; j++) {
            tab_complet[pos++] = value;
        }
    }

    return tab_complet;
}

void move_tab(int* tab, int ind_deb, int nb_num){
    int ind = 0;
    while(ind < ind_deb) {
        if(tab[ind] >= 0){
            ind++;
        }
        else{
            int space = 0;
            while(tab[ind] == -1){
                ind ++;
                space++;
            }
            if(nb_num <space){
                for(int i=0; i<nb_num; i++){
                    tab[ind-space+i] = tab[ind_deb+i];
                    tab[ind_deb+i] = -1;
                }
                return;
            }
            if(ind > ind_deb){
                for(int i=0; i<=ind-ind_deb; i++){
                    tab[ind-space+i] = tab[ind_deb+i];
                    tab[ind_deb+i] = -1;
                }
                return;
            }
        }
    }
}

long check_sum2(int nb_tab[],int taille) {
    unsigned long long size = 0;
    int* tab_complet = create_tab(nb_tab,taille,&size);
    if(size == 0){
        free(tab_complet);
        return -1;
    }
    for (unsigned long long ind = size - 1; ind < size; ind--) {
        if (tab_complet[ind] < 0) {
            continue;
        }
        int n = tab_complet[ind];
        unsigned long long start_bloc = ind;
        while (start_bloc > 0 && tab_complet[start_bloc - 1] == n) {
            start_bloc--;
        }
        int taille_bloc = ind - start_bloc + 1;
        move_tab(tab_complet, start_bloc, taille_bloc);
        ind = start_bloc;
    }
    unsigned long long res = calcul_sum(tab_complet,size);
    free(tab_complet);
    return res;
}
    

long check_sum1(int nb_tab[],int taille){
    long nb = 0;
    int ind = 0;
    int num_debut = 0;
    int id_num = 0;
    int ind_fin = taille - 1;
    int num_fin = ind_fin / 2;
    bool space = false;
    while(ind <= ind_fin) {
        if(space){
            if(nb_tab[ind] <= 0){
                ind++;
                space = false;
                continue;
            }
            nb = nb + id_num * num_fin;
            nb_tab[ind_fin]--;
            id_num++;
            if(nb_tab[ind_fin] <= 0) {
                ind_fin-=2;
                num_fin--;
            }
            nb_tab[ind]--;
        }
        else{
            nb = nb + id_num * num_debut;
            nb_tab[ind]--;
            id_num ++;
            if(nb_tab[ind] <= 0) {
                num_debut++;
                ind++;
                space = true;
            }
           
        }
    }
    return nb;
}

int traiter_fichier(FILE *fichier) {
    char donnes[30000];
    int nb_tab[30000];
    if (fgets(donnes, sizeof(donnes), fichier) == NULL) {
        return -1;
    }
    int taille = 0;
    for (int i = 0; donnes[i] != '\0'; i++) {
        if (donnes[i] >= '0' && donnes[i] <= '9') {
            nb_tab[taille++] = donnes[i] - '0';
        }
    }

    if (taille % 2 == 0) {
        taille--;
    }
    int nb_tab_copy[30000];
    for (int i = 0; i < taille; i++) {
        nb_tab_copy[i] = nb_tab[i];
    
    }
    unsigned long sum1 = check_sum1(nb_tab, taille);
    unsigned long sum2 = check_sum2(nb_tab_copy, taille);

    printf("P1 : %lu , P2 : %lu\n", sum1, sum2);
    return 0;
}


int main(void) {
    FILE *fichier = fopen("entree/docday9.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}
