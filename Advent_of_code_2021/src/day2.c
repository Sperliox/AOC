#include <stdio.h>
#include <string.h>


int traiter_fichier2(FILE* fichier) {
    int horizontal = 0;
    int vertical = 0;
    int aim = 0;
    char ligne[50];
    int val;
    char consigne[10];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%9s %d",consigne,&val);
        if(!strcmp(consigne,"forward")){
            horizontal+=val;
            vertical+=aim*val;
        }
        if(!strcmp(consigne,"up")){
            aim-=val;
        }
        if(!strcmp(consigne,"down")){
            aim+=val;
        }

    }
    return horizontal*vertical;
}

long traiter_fichier1(FILE* fichier) {
    int horizontal = 0;
    int vertical = 0;
    char ligne[50];
    int val;
    char consigne[10];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%9s %d",consigne,&val);
        if(!strcmp(consigne,"forward")){
            horizontal+=val;
        }
        if(!strcmp(consigne,"up")){
            vertical-=val;
        }
        if(!strcmp(consigne,"down")){
            vertical+=val;
        }

    }
    return horizontal*vertical;
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday2.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    long nb = traiter_fichier1(fichier);
    rewind(fichier);
    int nb2 = traiter_fichier2(fichier);
    printf("P1 : %ld\n",nb);
    printf("P2 : %d\n",nb2);
    fclose(fichier);
    return 0;
}