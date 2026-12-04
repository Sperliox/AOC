#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

int convert_cara(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 1;
    } else if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 27;
    }
    return -1;
}

int traiter_fichier2(FILE* fichier){
    int nb = 0;
    int nb_ligne = 0;
    char* lignes[3];
    char ligne[100];
    char commun[100];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        nb_ligne++;
        lignes[nb_ligne-1] = strdup(ligne);
        if (nb_ligne == 3){
            nb_ligne = 0;
            commun[0] = '\0';
            int pos = 0;
            int j =0;
            while(lignes[1][j]!='\0'){
                int l = 0;
                while (lignes[0][l]!='\0')
                {
                    if(lignes[1][j] == lignes[0][l]){
                        commun[pos] = lignes[1][j];
                        commun[pos+1] = '\0';
                        pos++;
                        break;
                    }
                    l++;
                }
                j++;
            }
            j =0;
            while(lignes[2][j]!='\0'){
                int l = 0;
                while(commun[l]!='\0'){
                    if(commun[l]==lignes[2][j]){
                        nb = nb + convert_cara(commun[l]);
                        break;
                    }
                    l++;
                }
                if(commun[l]==lignes[2][j]){
                    break;
                }
                j++;
            }
            for (int i=0; i<3; i++) {
                free(lignes[i]);
            }
        }
        else{
            continue;
        }
    }
    return nb;

}

int traiter_fichier(FILE* fichier) {
    int nb = 0;
    bool id;
    char ligne[100];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\n")] = 0;
        int taille = strlen(ligne);
        id = false;
        for(int i=0;i<(taille/2);i++){
            for(int j=(taille/2);j<taille;j++){
                if(ligne[i]==ligne[j]){
                    nb=nb+convert_cara(ligne[i]);
                    id = true;
                    break;
                }
            }
            if(id==true){
                break;
            }
        }
    }
    return nb;
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday3.txt", "r");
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