#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

int traiter_fichier2(FILE *f) {
    char fichier[20000];
    fread(fichier, 1, 20000, f);
    bool autorize = true;
    int len = strlen(fichier);
    int sum = 0;
    for (int i = 0; i < len - 4; i++) {
        if (strncmp(fichier + i, "do()", 4) ==0) {
            autorize = true; 
            i+=4;
        }
        if (i < len - 7 && strncmp(fichier + i, "don't()", 7) ==0) {
            autorize = false;
            i+=7;
        }
        if (strncmp(fichier + i, "mul(", 4) == 0 && autorize) {
            i +=4;
            int n1 =0;
            int n2 = 0;
            while (isdigit(fichier[i])) {
                n1= n1 * 10 +(fichier[i]-'0');
                i++;
            }
            if (fichier[i] == ',') {
                i++;
                while (isdigit(fichier[i])) {
                    n2= n2 * 10 + (fichier[i]-'0');
                    i++;
                }
            }            
            if (fichier[i] != ')') {
                n1 = 0; 
            }
            sum += n1 * n2; 
        }
    }
    return sum;
}

int traiter_fichier(FILE *f) {
    char fichier[20000];
    fread(fichier, 1, 20000, f);
    int len = strlen(fichier);
    int sum = 0;
    for (int i = 0; i < len - 4; i++) {
        if (strncmp(fichier + i, "mul(", 4) == 0) {
            i += 4; 
            int n1 = 0;
            int n2 = 0;            
            while (isdigit(fichier[i])) {
                n1 = n1 * 10 + (fichier[i]-'0');
                i++;
            }
                if (fichier[i] == ',') {
                i++;
                while (isdigit(fichier[i])) {
                    n2 = n2 * 10 + (fichier[i]-'0');
                    i++;
                }
            }
            if (fichier[i] != ')') {
                n1 = 0; 
                n2 =0;
            }
            
            sum += n1 * n2;  
        }
    }
    return sum;
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday3.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int res1 = traiter_fichier(fichier);
    rewind(fichier);
    int res2 = traiter_fichier2(fichier);
    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
    fclose(fichier);
    return 0;
}
