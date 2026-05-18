#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>


long calculer_miroir2(long a, long b) {
    long sum = 0;
    char n[32];
    for (long i = a; i <= b; i++) {
        sprintf(n, "%ld", i);
        int len = strlen(n);
        for (int j = 1; j <= len / 2; j++) {
            if (len % j != 0){
                continue;
            }
            int repetition = len / j;
            char seq[32];
            strncpy(seq, n, j);
            seq[j] = '\0';
            char n2[32] = "";
            for (int k = 0; k < repetition; k++) {
                strcat(n2, seq);
            }
            if (strcmp(n, n2) == 0) {
                sum += i;
                break;
            }
        }
    }

    return sum;
}

long calculer_miroir(long a,long b){
    int len = 0;
    long sum = 0;
    char n[32];
    int millieu = 0;
    for(long i=a;i<=b;i++){
        sprintf(n,"%ld",i);
        len = strlen(n);
        if(len%2){
            continue;
        }
        millieu = len/2;
        if(strncmp(n,n+millieu,millieu)==0){
            sum+=i;
        }
    }
    return sum;
}



long traiter_fichier(FILE* fichier,long (*calculer_miroir)(long, long))
{
    char buffer[4096];
    size_t n;
    long resp = 0;
    long a = 0, b = 0;
    int state = 0; //0 : a; 1 : - ; 2 : b
    while ((n = fread(buffer, 1, sizeof(buffer), fichier)) > 0) {
        for (size_t i = 0; i < n; i++) {
            char c = buffer[i];
            switch (state) {
                case 0:
                    if (isdigit((unsigned char)c)) {
                        a = a * 10 + (c - '0');
                    } else if (c == '-') {
                        state = 1;
                    }
                    break;

                case 1:
                    if (isdigit((unsigned char)c)) {
                        b = c - '0';
                        state = 2;
                    }
                    break;

                case 2:
                    if (isdigit((unsigned char)c)) {
                        b = b * 10 + (c - '0');
                    } else if (c == ',') {
                        resp +=calculer_miroir(a,b);
                        a = 0;
                        b = 0;
                        state = 0;
                    }
                    break;
            }
        }
    }
    if (state == 2) {
        resp +=calculer_miroir(a,b);
    }
    return resp; 
}




int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday2.txt", "r");
    if (fichier == NULL) {  
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    long res1 = traiter_fichier(fichier, calculer_miroir);
    rewind(fichier);
    long res2 = traiter_fichier(fichier, calculer_miroir2);
    printf("P1 : %ld\n", res1);
    printf("P2 : %ld\n", res2);
    fclose(fichier);
    return 0;
}