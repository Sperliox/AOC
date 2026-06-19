#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int ind_1;
    int ind_2;
    int ind_3;
    int ind_4;
    int ind_5;
    char lett;
}Data;

void libere_data(Data** tab) {
    for(int i=0; i<200; i++) {
        free(tab[i]);
    }
    free(tab);
}

void verif_mess_rec(char ligne[150], Data** t, int ind_ligne, int ind_t, int* results, int* count) {
    if (ind_ligne < 0 || ind_t < 0 || ind_t > 199 || !t[ind_t]) {
        return;
    }
    if (t[ind_t]->lett != '\0') {
        if (ligne[ind_ligne] == t[ind_t]->lett) {
            results[(*count)++] = ind_ligne + 1;
        }
        return;
    }
    int start = ind_ligne;
    if (t[ind_t]->ind_4 != -1) {
        int res_l1[10]; 
        int count_l1 = 0;
        verif_mess_rec(ligne, t, start, t[ind_t]->ind_1, res_l1, &count_l1);
        for (int i = 0; i < count_l1 && i < 10; i++) {
            if (t[ind_t]->ind_2 != -1) {
                verif_mess_rec(ligne, t, res_l1[i], t[ind_t]->ind_2, results, count);
            } else {
                results[(*count)++] = res_l1[i];
            }
        }
        if (t[ind_t]->ind_3 == ind_t && start != ind_ligne) {
            return; 
        }
        int res_r1[10]; 
        int count_r1 = 0;
        verif_mess_rec(ligne, t, start, t[ind_t]->ind_3, res_r1, &count_r1);
        for (int i = 0; i < count_r1 && i < 10; i++) {
            if (t[ind_t]->ind_4 == ind_t && res_r1[i] == start) continue;
            int res_r2[10]; 
            int count_r2 = 0;
            verif_mess_rec(ligne, t, res_r1[i], t[ind_t]->ind_4, res_r2, &count_r2);
            for (int j = 0; j < count_r2 && i < 10; j++) {
                if (t[ind_t]->ind_5 != -1) {
                    verif_mess_rec(ligne, t, res_r2[j], t[ind_t]->ind_5, results, count);
                } else {
                    results[(*count)++] = res_r2[j];
                }
            }
        }
        return;
    }
    int res_s1[10]; 
    int count_s1 = 0;
    verif_mess_rec(ligne, t, start, t[ind_t]->ind_1, res_s1, &count_s1);
    for (int i = 0; i < count_s1 && i < 10; i++) {
        if (t[ind_t]->ind_2 != -1) {
            verif_mess_rec(ligne, t, res_s1[i], t[ind_t]->ind_2, results, count);
        } else {
            results[(*count)++] = res_s1[i];
        }
    }
    if (t[ind_t]->ind_3 != -1) {
        verif_mess_rec(ligne, t, start, t[ind_t]->ind_3, results, count);
    }
}

int verifier_message(char ligne[150], Data** t) {
    int results[10];
    int count = 0;
    verif_mess_rec(ligne, t, 0, 0, results, &count);
    for (int i = 0; i < count && i < 10; i++) {
        int fin = results[i];
        if (ligne[fin] == '\0' || ligne[fin] == '\n' || ligne[fin] == '\r') {
            return 1;
        }
    }
    return 0;
}


void lire_fichier(FILE* fichier) {
    long long res1 = 0;
    long long res2 = 0;
    char ligne[150];
    int nb, pos1, pos2, pos3, pos4, pos5;
    char terminal;
    Data** tab = calloc(200, sizeof(Data*));
    Data** tab2 = calloc(200,sizeof(Data*));
    int mess = 0;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (mess) {
            res1 += verifier_message(ligne, tab);
            res2 += verifier_message(ligne,tab2);
            continue;
        }
        if (ligne[0] == '\n') {
            tab2[8]->ind_3 = 42;
            tab2[8]->ind_4 = 8;
            tab2[11]->ind_3 = 42;
            tab2[11]->ind_4 = 11;
            tab2[11]->ind_5 = 31;
            mess = 1;
            continue;
        }
        terminal = '\0';
        pos1 = -1;
        pos2 = -1;
        pos3 = -1;
        pos4 = -1;
        pos5 = -1;
        if (sscanf(ligne, "%d: \"%c\"", &nb, &terminal) == 2) {}
        else if (sscanf(ligne, "%d: %d %d | %d %d", &nb, &pos1, &pos2, &pos3, &pos4) == 5) {}
        else if (sscanf(ligne, "%d: %d %d", &nb, &pos1, &pos2) == 3) {}
        else if (sscanf(ligne, "%d: %d | %d",&nb,&pos1 ,&pos3) == 3) {}
        else if (sscanf(ligne, "%d: %d",&nb,&pos1) == 2) {}
        else {
            printf("%s",ligne);
            printf("Ligne invalide\n");
            libere_data(tab);
            return;
        }
        tab[nb] = malloc(sizeof(Data));
        tab[nb]->ind_1 = pos1;
        tab[nb]->ind_2 = pos2;
        tab[nb]->ind_3 = pos3;
        tab[nb]->ind_4 = pos4;
        tab[nb]->lett = terminal;
        tab[nb]->ind_5 = pos5;
        tab2[nb] = malloc(sizeof(Data));
        tab2[nb]->ind_1 = pos1;
        tab2[nb]->ind_2 = pos2;
        tab2[nb]->ind_3 = pos3;
        tab2[nb]->ind_4 = pos4;
        tab2[nb]->lett = terminal;
        tab2[nb]->ind_5 = pos5;
    }
    printf("P1 : %lld\n", res1);
    printf("P2 : %lld\n", res2);
    libere_data(tab);
    libere_data(tab2);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday19.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}