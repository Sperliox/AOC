#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>


int est_ligne_vide(const char* ligne){
    for (int i = 0; ligne[i] != '\0'; i++) {
        if (!isspace((unsigned char)ligne[i])) {
            return 0; 
        }
    }
    return 1; 
}

int traiter_fichier2(FILE* fichier){
    int nb;
    int nb_max[3];
    nb_max[0] =0;
    nb_max[1] = 0;
    nb_max[2] = 0;
    char ligne[100];
    int sum_nain = 0;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL){
        if(est_ligne_vide(ligne)){
            if(nb_max[0]<sum_nain){
                nb_max[2] = nb_max[1];
                nb_max[1] = nb_max[0];
                nb_max[0] = sum_nain;
            }
            else{
                if(nb_max[1]<sum_nain){
                    nb_max[2] = nb_max[1];
                    nb_max[1] = sum_nain;
                }
                else{
                    if(nb_max[2]<sum_nain){
                        nb_max[2] = sum_nain;
                    }
                }
            }
            sum_nain = 0;
        }
        else {
            nb = atoi(ligne);
            if (nb == 0 && ligne[0] != '0') {  // vérifier si ce n'est pas un entier valide
                fprintf(stderr, "Erreur: ligne invalide '%s'\n", ligne);
                return 1;
                }
            sum_nain = sum_nain + nb;
            nb = 0;
        }
    }
    if(nb_max[0]<sum_nain){
        nb_max[2] = nb_max[1];
        nb_max[1] = nb_max[0];
        nb_max[0] = sum_nain;
    }
    else{
        if(nb_max[1]<sum_nain){
            nb_max[2] = nb_max[1];
            nb_max[1] = sum_nain;
        }
        else{
            if(nb_max[2]<sum_nain){
                nb_max[2] = sum_nain;
            }
        }
    }
    return nb_max[0]+nb_max[1]+nb_max[2];
}

int traiter_fichier(FILE* fichier){
    int nb;
    int nb_max = 0;
    char ligne[100];
    int sum_nain = 0;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL){
        if(est_ligne_vide(ligne)){
            if(nb_max<sum_nain){
                nb_max = sum_nain;
            }
            sum_nain = 0;
        }
        else {
            nb = atoi(ligne);
            if (nb == 0 && ligne[0] != '0') {  // vérifier si ce n'est pas un entier valide
                fprintf(stderr, "Erreur: ligne invalide '%s'\n", ligne);
                return 1;
                }
            sum_nain = sum_nain + nb;
            nb = 0;
        }
    }
    if(nb_max<sum_nain){
        nb_max = sum_nain;
    }
    return nb_max;
}

int main(void){
    FILE *fichier;
    fichier = fopen("entree/docday1.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1; 
    }
    int nb1 = traiter_fichier(fichier);
    printf("P1 : %d\n",nb1);
    rewind(fichier);
    int nb2 = traiter_fichier2(fichier);
    printf("P2 : %d\n",nb2);
    fclose(fichier);
    return 0;
}