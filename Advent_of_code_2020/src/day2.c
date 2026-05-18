#include <stdio.h>
#include <string.h>


int valid_mdp1(int v_min, int v_max,char c, char mdp[50]){
    int cpt = 0;
    for(int i=0; mdp[i] != '\0'; i++){
        if(mdp[i] == c){
            cpt++;
        }
    }
    return (cpt >= v_min && cpt <= v_max);
}

int valid_mdp2(int ind1, int ind2, char c, const char *mdp) {
    int len = strlen(mdp);
    ind1--;
    ind2--;
    if (ind1 < 0 || ind2 < 0 || ind1 > len || ind2 > len) {
        return 0;
    }
    return (mdp[ind1] == c) != (mdp[ind2] == c);
}

void lire_fichier(FILE* fichier) {
    int res1 = 0;
    int res2 = 0;
    char ligne[50];
    int v_min, v_max;
    char c;
    char mdp[50];

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne, "%d-%d %c: %49s", &v_min, &v_max, &c, mdp);
        res1 += valid_mdp1(v_min, v_max, c, mdp);
        res2 += valid_mdp2(v_min, v_max, c, mdp);
    }

    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday2.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}