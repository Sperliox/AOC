#include <stdio.h>
#include <string.h>

#define MAX 150
char grille[MAX][MAX];
long count[MAX][MAX] = {0}; //nombre de facon d'atteintre [i][j]
int nblignes = 0;
int nbcolonnes = 0;


long remplir_grille(){
    long res = 0;
    for(int i=0;i<nblignes;i++){
        for(int j=0;j<nbcolonnes;j++){
            if(grille[i][j] == 'S'){ //départ
                count[i][j] = 1;
                grille[i][j] = '|';
            }
            else if((grille[i][j]=='.' && grille[i-1][j]=='|') || (grille[i][j]=='|' && grille[i-1][j]=='|')){
                grille[i][j] = '|';
                count[i][j]+= count[i-1][j];
            }
            else if(grille[i][j]=='^' && grille[i-1][j]=='|'){ //split
                grille[i][j-1]='|';
                grille[i][j+1]='|';
                count[i][j-1]+=count[i-1][j];
                count[i][j+1]+=count[i-1][j];
                res++;
            }
        }
    }
    return res;
}

long traiter_fichier1(FILE* fichier) {
    char ligne[MAX];
    nblignes = 0;
    nbcolonnes = 0;
    while (nblignes < MAX && fgets(ligne, sizeof(ligne), fichier)) {
        ligne[strcspn(ligne, "\n")] = '\0';
        strncpy(grille[nblignes], ligne, MAX);
        if ((int)strlen(ligne) > nbcolonnes) nbcolonnes = strlen(ligne);
        nblignes++;
    }
    return remplir_grille();
}

long traiter_fichier2(FILE* fichier){
    traiter_fichier1(fichier);
    long res = 0;
    for(int i=0;i<nbcolonnes;i++){
        res+=count[nblignes-1][i];
    }
    return res;
}

int main(void) {
    FILE *fichier = fopen("entree/docday7.txt", "r");
    if (!fichier) {
        perror("Impossible d'ouvrir le fichier");
        return 1;
    }
    long long res1 = traiter_fichier1(fichier);
    rewind(fichier);
    long long res2 = traiter_fichier2(fichier);
    printf("P1 : %lld\n", res1);
    printf("P2 : %lld\n", res2);
    fclose(fichier);
    return 0;
}
