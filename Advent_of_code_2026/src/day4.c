#include <stdio.h>
#include <string.h>

int nb_carac_patern(char *ligne) {
    int n = (int) strlen(ligne)-1;
    for (int i = 1; i <= n; i++) {
        char pattern[n];
        memset(pattern, '?', i);
        int ok = 1;
        for(int j=0; j<n; j++ ) {
            if(ligne[j] == '?') {
                continue;
            }
            if(pattern[j%i] == '?') {
                pattern[j%i] = ligne[j];
            }
            if(pattern[j%i] != ligne[j]) {
                ok = 0;
                break;
            }
        }
        if(ok) {
            return i;
        }
    }
    return 0;
}

int traiter_fichier2(FILE* fichier) {
    char ligne[30000];
    size_t len = 0;
    int c;
    while ((c = fgetc(fichier)) != EOF && len < 300000) {
        if (c != '\n' && c != '\r')
            ligne[len++] = (char)c;
    }
    ligne[len] = '\0';
    return nb_carac_patern(ligne);
}

int traiter_fichier1(FILE* fichier) {
    int res = 0;
    char ligne[20];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        res+=nb_carac_patern(ligne);
    }
    return res;
}



int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday4.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int res1 = traiter_fichier1(fichier);
    printf("P1 : %d\n",res1);
    rewind(fichier);
    int res2 = traiter_fichier2(fichier);
    printf("P2 : %d\n",res2);
    fclose(fichier);
    return 0;
}