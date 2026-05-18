#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    long debut;
    long fin;
} Interval;


static int comparaison(const void* a, const void* b) {
    const Interval* ia = a;
    const Interval* ib = b;
    if (ia->debut < ib->debut) return -1;
    if (ia->debut > ib->debut) return 1;
    return 0;
}

int fusionner(Interval* t, int n) {
    qsort(t, n, sizeof(Interval), comparaison);
    int j = 0;
    for (int i = 1; i < n; i++) {
        if (t[i].debut <= t[j].fin + 1) {
            if (t[i].fin > t[j].fin)
                t[j].fin = t[i].fin;
        } else {
            j++;
            t[j] = t[i];
        }
    }
    return j + 1;
}



bool recherche(long valeur, Interval* intervalles, int nb_intervalles) {
    int gauche = 0;
    int droite = nb_intervalles - 1;
    while (gauche <= droite) {
        int milieu = (gauche + droite) / 2;
        long debut = intervalles[milieu].debut;
        long fin   = intervalles[milieu].fin;
        if (valeur < debut) {
            droite = milieu - 1;
        }
        else if (valeur > fin) {
            gauche = milieu + 1;
        }
        else {
            return true;
        }
    }
    return false;
}



long traiter_fichier1(FILE *fichier) {
    char ligne[50];
    Interval range[200];
    int nb_intervalle = 0;
    long cpt = 0;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        if (ligne[0] == '\n' || ligne[0] == '\0')
            break;
        long a, b;
        sscanf(ligne, "%ld-%ld", &a, &b);
        range[nb_intervalle].debut = a;
        range[nb_intervalle].fin = b;
        nb_intervalle++;
    }
    nb_intervalle = fusionner(range,nb_intervalle);
    while (fgets(ligne, sizeof(ligne), fichier)) {
        char *end;
        long nb = strtol(ligne, &end, 10);
        if (end != ligne) {
            if (recherche(nb, range, nb_intervalle))
                cpt++;
        }
    }
    return cpt;
}

long long traiter_fichier2(FILE *fichier) {
    char ligne[50];
    Interval range[200];
    int nb_intervalle = 0;
    long long cpt = 0;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        if (ligne[0] == '\n' || ligne[0] == '\0')
            break;
        long a, b;
        sscanf(ligne, "%ld-%ld", &a, &b);
        range[nb_intervalle].debut = a;
        range[nb_intervalle].fin = b;
        nb_intervalle++;
    }
    nb_intervalle = fusionner(range,nb_intervalle);
    for(int i=0;i<nb_intervalle;i++){
        cpt+=(range[i].fin - range[i].debut+1);
    }
    return cpt;
}




int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday5.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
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