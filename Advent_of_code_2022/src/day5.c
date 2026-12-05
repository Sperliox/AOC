#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../../lib/stack.h"

void traiter_fichier(FILE *fichier) {
    Stack* tab_s1[9];
    Stack* tab_s2[9];
    for(int i=0; i<9; i++) {
        Stack* s = stack_create(100, sizeof(char));
        tab_s1[i] = s;
        Stack* s2 = stack_create(100, sizeof(char));
        tab_s2[i] = s2;
    }
    Stack* s = stack_create(100, sizeof(char));
    char ligne[100];
    char lignes[8][100];
    int nb_lignes = 0;
    while (nb_lignes < 8 && fgets(ligne, sizeof(ligne), fichier)) {
        strcpy(lignes[nb_lignes], ligne);
        nb_lignes++;
    }
    for (int i = nb_lignes - 1; i >= 0; i--) {
        for (int col = 0; col < 9; col++) {
            int pos = 1 + 4 * col;
            char c = lignes[i][pos];
            if (c >= 'A' && c <= 'Z') {
                stack_push(tab_s1[col], &c);
                stack_push(tab_s2[col], &c);
            }
        }
    }
    int nb, dep, arr;
    char c;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
            if(sscanf(ligne,"move %d from %d to %d",&nb,&dep,&arr) != 3 ) {
                continue;
            }        
            for(int i=0;i<nb;i++){
                stack_pop(tab_s1[dep-1], &c);
                stack_push(tab_s1[arr-1], &c);
                stack_pop(tab_s2[dep-1], &c);
                stack_push(s,&c);
            }
            for(int i=0;i<nb;i++){
                stack_pop(s, &c);
                stack_push(tab_s2[arr-1], &c);
            }
    }
    char* rep1 = malloc(10*sizeof(char));
    char* rep2 = malloc(10*sizeof(char));
    for(int i=0;i<9;i++){
        stack_pop(tab_s1[i], &c);
        rep1[i] = c;
        stack_pop(tab_s2[i], &c);
        rep2[i] = c;
    }
    rep1[9] = '\0';
    rep2[9] = '\0';
    for(int i=0; i<9; i++) {
        stack_free(tab_s2[i]);
        stack_free(tab_s1[i]);
    }
    stack_free(s);
    printf("P1 : %s\n",rep1);
    printf("P2 : %s\n",rep2);
    free(rep1);
    free(rep2);
}

int main(void) {
    FILE *fichier = fopen("entree/docday5.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}
