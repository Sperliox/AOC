#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void echanger(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int tableau[], int bas, int haut) {
    int pivot = tableau[haut];
    int i = bas - 1;

    for (int j = bas; j < haut; j++) {
        if (tableau[j] <= pivot) {
            i++;
            echanger(&tableau[i], &tableau[j]);
        }
    }
    echanger(&tableau[i + 1], &tableau[haut]);
    return i + 1;
}

void triRapide(int tableau[], int bas, int haut) {
    if (bas < haut) {
        int indicePivot = partition(tableau, bas, haut);
        triRapide(tableau, bas, indicePivot - 1);
        triRapide(tableau, indicePivot + 1, haut);
    }
}

int traiter_fichier2(FILE* fichier){
    int nb=0;
    char ligne[100];
    int n;
    int* tab2 = (int*) malloc(1000000*sizeof(int));
    int tab1[1000];
    for(int i=0;i<1000000;i++){
        tab2[i] = 0;
    }
    int j = 0;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        char* espace = strchr(ligne, ' ');
        *espace = '\0';
        tab1[j] = atoi(ligne);
        n = atoi(espace+1);
        tab2[n] = tab2[n]+1;
        j=j+1;
    }
    for(int i=0;i<1000;i++){
        nb = nb + tab1[i]*tab2[tab1[i]];
    }
    free(tab2);
    return nb;
}


int traiter_fichier(FILE* fichier) {
    int nb = 0;
    char ligne[100];
    int j = 0;
    int tab1[1000];
    int tab2[1000];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        char* espace = strchr(ligne, ' ');
        *espace = '\0';
        tab1[j] = atoi(ligne);
        tab2[j] = atoi(espace + 1);

        j=j+1;
    }
    triRapide(tab1,0,999);
    triRapide(tab2,0,999);
    for(int i=0;i<1000;i++){
        if (tab1[i]<tab2[i]){
            nb=nb + tab2[i]-tab1[i];
        }
        else{
            nb = nb + tab1[i]-tab2[i];
        }
    }
    return nb;
}



int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday1.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int res1 = traiter_fichier(fichier);
    rewind(fichier);
    int res2 = traiter_fichier2(fichier);
    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
    fclose(fichier);
    return 0;
}