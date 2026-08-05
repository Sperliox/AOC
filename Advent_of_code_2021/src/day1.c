#include <stdio.h>
#include <string.h>


int traiter_fichier2(FILE* fichier) {
    int nb = 0;
    int val[3];
    int nouvelle_val; 
    int n = 0;
    while (n < 3 && fscanf(fichier, "%d", &val[n]) == 1) {
        n++;
    }
    if (n < 3)
        return 0;
    while (fscanf(fichier, "%d", &nouvelle_val) == 1) {
        int A = val[0] + val[1] + val[2];
        int B = val[1] + val[2] + nouvelle_val;
        if (B > A){
            nb++;
        }
        val[0] = val[1];
        val[1] = val[2];
        val[2] = nouvelle_val;
    }
    return nb;
}

int traiter_fichier1(FILE* fichier) {
    int nb = 0;
    char ligne[10];
    int prec = -1;
    int val;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%d",&val);
        if(prec != -1 && val > prec ){
            nb++;
        }
        prec = val;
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
    int nb = traiter_fichier1(fichier);
    rewind(fichier);
    int nb2 = traiter_fichier2(fichier);
    printf("P1 : %d\n",nb);
    printf("P2 : %d\n",nb2);
    fclose(fichier);
    return 0;
}