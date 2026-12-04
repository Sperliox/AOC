#include <stdlib.h>
#include <stdio.h>
#include <string.h>


#define R 0
#define O 1
#define Y 2
#define G 3
#define B 4
#define V 5

int calculer_deplacement(int cible, int curr) {
    int d = (cible - curr + 6) % 6;
    return (d == 0) ? 6 : d;
}




void traiter_fichier(FILE* fichier) {
    int dep = 0;
    int maxi = 0;
    int tab[6] = {0,0,0,0,0,0};
    int c;
    int curr = R;
    while ((c = fgetc(fichier)) != EOF) {
        switch (c) {
            case 'r':
                dep += calculer_deplacement(R, curr);
                curr = R;
                tab[0]++;
                break;
            case 'o':
                dep += calculer_deplacement(O, curr);
                curr = O;
                tab[1]++;
                break;
            case 'y':
                dep += calculer_deplacement(Y, curr);
                curr = Y;
                tab[2]++;
                break;
            case 'g':
                dep += calculer_deplacement(G, curr);
                curr = G;
                tab[3]++;
                break;
            case 'b':
                dep += calculer_deplacement(B, curr);
                curr = B;
                tab[4]++;
                break;
            case 'v':
                dep += calculer_deplacement(V, curr);
                curr = V;
                tab[5]++;
                break;
            case '\n':
                continue;
            default:
                printf("%c\n", c);
                return;
        }
    }
    printf("P1 : %d\n",dep);
    int last = R;
    if (tab[0] != 0) maxi += 6*tab[0];
    if (tab[5] != 0) {maxi += calculer_deplacement(V, last) + 6*(tab[5]-1); last = V;}
    if (tab[4] != 0) {maxi += calculer_deplacement(B, last) + 6*(tab[4]-1); last = B;}
    if (tab[3] != 0) {maxi += calculer_deplacement(G, last) + 6*(tab[3]-1); last = G;}
    if (tab[2] != 0) {maxi += calculer_deplacement(Y, last) + 6*(tab[2]-1); last = Y;}
    if (tab[1] != 0) {maxi += calculer_deplacement(O, last) + 6*(tab[1]-1);}
    printf("P2 : %d\n",maxi);
}



int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday2.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}