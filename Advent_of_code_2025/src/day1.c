#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int traiter_fichier2(FILE* fichier) {
    int nb = 0;
    int valeur = 50;
    int val;
    char sens;
    while (fscanf(fichier, "%c%d", &sens, &val) != EOF) {
        if (sens == 'R') {
            for(int i=0;i<val;i++){
                valeur = (valeur+1)%100;
                if(valeur==0){
                    nb++;
                }
            }
        } 
        else if (sens == 'L') {
            for(int i=0;i<val;i++){
                valeur = (valeur-1)%100;
                if(valeur==0){
                    nb++;
                }
            }
        }
    }
    return nb;
}



int traiter_fichier1(FILE* fichier) {
    int nb = 0;
    int valeur = 50;
    char ligne[10];
    int val;
    char sens;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%c%d",&sens,&val);
        if(sens == 'R'){
            valeur = (valeur + val)%100;
        }
        if(sens == 'L'){
            valeur = (valeur-val)%100;
        }
        if(valeur == 0){
            nb++;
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
    int res1 = traiter_fichier1(fichier);
    rewind(fichier);
    int res2 = traiter_fichier2(fichier);
    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
    fclose(fichier);
    return 0;
}