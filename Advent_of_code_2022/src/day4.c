#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

int traiter_fichier2(FILE* fichier) {
    int nb = 0;
    int d1,f1,d2,f2;
    char ligne[100];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\n\r")] = '\0';
        sscanf(ligne, "%d-%d,%d-%d", &d1, &f1, &d2, &f2);
        if ((d1<=d2 && d2<=f1)||(d2<=d1 && d1<=f2)){
            nb++;
        }
    }
    return nb;
}



int traiter_fichier(FILE* fichier) {
    int nb = 0;
    int d1,f1,d2,f2;
    char ligne[100];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\n\r")] = '\0';
        sscanf(ligne, "%d-%d,%d-%d", &d1, &f1, &d2, &f2);
        if ((d1<=d2 && f2<=f1)||(d2<=d1 && f1<=f2)){
            nb++;
        }
    }
    return nb;
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday4.txt", "r");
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