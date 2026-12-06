#include <stdio.h>
#include <string.h>

int chercher_paterne(const char f[5000], int len, int len_pattern) {
    for(int i=len_pattern; i<len; i++) {
        int diff = 1;
        for(int j=i-len_pattern; j<i; j++) {
            for(int k=j+1; k<i; k++) {
                if(f[j] == f[k]) {
                    diff = 0;
                    break;
                }
            }
            if(!diff) {
                break;
            }
        }
        if(diff) {
            return i;
        }
    }
    return -1;
}

void traiter_fichier(FILE *f) {
    char fichier[5000];
    fread(fichier, 1, 5000, f);
    int len = strlen(fichier);
    int n1 = chercher_paterne(fichier, len, 4);
    int n2 = chercher_paterne(fichier, len, 14);
    printf("P1 : %d\n", n1);
    printf("P2 : %d\n", n2);
}


int main(){
    FILE *f = fopen("entree/docday6.txt", "r");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return 0;
    }
    traiter_fichier(f); 
    fclose(f); 
    return 0;
}



