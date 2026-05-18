#include <stdio.h>
#include <string.h>
#include <stdbool.h>



int traiter_fichier(FILE* fichier) {
    int cpt = 0;
    char ligne[256];
    char grilles[6][3][4];
    int t0 = 7;
    int t1 = 7;
    int t2 = 7;
    int t3 = 7;
    int t4 = 5;
    int t5 = 6;
    for (int g = 0; g < 6; g++) {
        if (!fgets(ligne, sizeof(ligne), fichier))
            return -2;
        ligne[strcspn(ligne, "\n")] = 0;
        for (int i = 0; i < 3; i++) {
            if (!fgets(ligne, sizeof(ligne), fichier))
                return -2;
            ligne[strcspn(ligne, "\n")] = 0;
            memcpy(grilles[g][i], ligne, 3);
            grilles[g][i][3] = '\0';
        }
    }
    if (fgets(ligne, sizeof(ligne), fichier)) {
    ligne[strcspn(ligne, "\n")] = 0;
        if (strlen(ligne) > 0) {
        fseek(fichier, -((long)strlen(ligne)+1), SEEK_CUR);
        }
    }
    for(int i=0;i<5;i++){
        if (fgets(ligne, sizeof(ligne), fichier)) {
            continue;
        }
        continue;
    }
    int w,l,n0, n1, n2, n3, n4, n5;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        ligne[strcspn(ligne, "\n")] = 0;
        sscanf(ligne,"%dx%d: %d %d %d %d %d %d",&w,&l, &n0, &n1, &n2, &n3, &n4, &n5);
        if(n0*t0 + n1*t1 + n2*t2 + n3*t3 + n4*t4 + n5*t5 < w*l){
            cpt++;
        }
    }
    return cpt;
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday12.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int nb = traiter_fichier(fichier);
    printf("P1 : %d\n",nb);
    fclose(fichier);
    return 0;
}