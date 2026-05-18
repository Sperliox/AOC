#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NMAX 500

bool rectangle_inside(int x1,int y1,int x2,int y2, int pts[][2], int nb_ligne) {
    int xmin = x1 < x2 ? x1 : x2;
    int xmax = x1 > x2 ? x1 : x2;
    int ymin = y1 < y2 ? y1 : y2;
    int ymax = y1 > y2 ? y1 : y2;
    for(int i=0;i<nb_ligne;i++) {
        int next = (i+1)%nb_ligne;
        bool outside = 
            (pts[i][1] >= ymax && pts[next][1] >= ymax) ||
            (pts[i][1] <= ymin && pts[next][1] <= ymin) ||
            (pts[i][0] >= xmax && pts[next][0] >= xmax) ||
            (pts[i][0] <= xmin && pts[next][0] <= xmin);
        if(!outside){
            return false;
        }
    }
    return true;
}

long long traiter_fichier(FILE* fichier,bool inscrit) {
    long long area = 0;
    long long area_max = 0;
    char ligne[100];
    int a,b;
    int pts[NMAX][2];
    int nb_ligne = 0;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%d,%d",&a,&b);
        pts[nb_ligne][0] = a;
        pts[nb_ligne++][1] = b;
    } 
    for(int i = 0;i<nb_ligne;i++) {
        for(int j=i+1;j<nb_ligne;j++) {
            int x1 = pts[i][0];
            int y1 = pts[i][1];
            int x2 = pts[j][0];
            int y2 = pts[j][1];
            if(inscrit){
                if (!rectangle_inside(x1,y1,x2,y2,pts,nb_ligne))
                    continue;
            }
            long long dx = (x1 -x2) < 0 ? (x2 - x1) +1 : (x1 - x2) +1;
            long long dy = (y1 -y2) < 0 ? (y2 - y1) +1 : (y1 - y2) +1;
            area = dx*dy;
            if(area> area_max){
                area_max = area;
            }
        }
    }
    return area_max;
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday9.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    long long res1 = traiter_fichier(fichier, false);
    rewind(fichier);
    long long res2 = traiter_fichier(fichier, true);
    printf("P1 : %lld\n", res1);
    printf("P2 : %lld\n", res2);
    fclose(fichier);
    return 0;
}