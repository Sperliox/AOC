#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../../lib/graph.h"

long long parcours_recursif_aux(Graphe* g, int sommet, int* vu, long long* nb_bag, int* nb_bags, long long* nb) {
    struct ldc* l = g->link->data[sommet];
    long long total = 0;
    for (unsigned int i = 0; i < ldc_taille(l); i++) {
        void* d = ldc_recupere_nieme(l, i)->data;
        char name[256];
        long nb_in;
        if (sscanf(d, "%255[^-]-%ld", name, &nb_in) != 2) {
            strncpy(name, d, 255);
            name[255] = '\0';
            nb_in = 0;
        }
        int* neighbor_ptr = (int*)get_value(g->dico, name);
        if (!neighbor_ptr) {
            total += nb_in;
            continue;
        }
        int neighbor = *neighbor_ptr;
        if (!vu[neighbor]) {
            vu[neighbor] = 1;
            (*nb)++;
            parcours_recursif_aux(g, neighbor, vu, nb_bag, nb_bags, nb);
        }
        total += nb_in * (nb_bag[neighbor] + 1);
    }
    nb_bag[sommet] = total;
    return total;
}

long long parcours(Graphe* g, int* nb_bags) {
    if (g == NULL || g->dico == NULL || g->link == NULL) {
        return -1;
    }
    int* vu = calloc(g->dico->size, sizeof(int));
    if (vu == NULL) {
        return -1;
    }
    long long* nb_bag = calloc(g->dico->size, sizeof(long long));
    if (nb_bag == NULL) {
        free(vu);
        return -1;
    }
    int* start_ptr = (int*)get_value(g->dico, "shiny gold");
    if (start_ptr == NULL) {
        free(vu);
        free(nb_bag);
        return -1;
    }
    int start = *start_ptr;
    long long nb = 0;
    vu[start] = 1;
    parcours_recursif_aux(g, start, vu, nb_bag, nb_bags, &nb);
    if(nb_bags){
        *nb_bags = nb_bag[start];
    }
    free(vu);
    free(nb_bag);
    return nb;
}


void lire_fichier(FILE* fichier) {
    int res1 = 0;
    int res2 = 0;
    char ligne[500];
    Graphe* g1 = create_graphe(TYPE_STRING);
    Graphe* g2 = create_graphe(TYPE_STRING);
    if (!g1 || !g2) {
        fprintf(stderr, "Erreur : impossible de créer le graphe\n");
        return;
    }
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        char *end = strstr(ligne, " bags");
        if (!end) {
            fprintf(stderr, "Ligne invalide : %s\n", ligne);
            continue;
        }
        int len = end - ligne;
        if (len >= 63)
            len = 63;
        char container[64];
        strncpy(container, ligne, len);
        container[len] = '\0';
        char *p = strstr(ligne, "contain");
        if (!p) {
            fprintf(stderr, "Mot 'contain' absent : %s\n", ligne);
            continue;
        }
        p += strlen("contain");
        if (strstr(p, "no other bags")) {
            continue;
        }
        while (*p) {
            while (*p == ' ' || *p == ',')
                p++;

            if (*p == '\0' || *p == '\n')
                break;
            char *old = p;

            long nb = strtol(p, &p, 10);
            if (old == p) {
                fprintf(stderr, "Erreur parsing quantité : %s\n", ligne);
                break;
            }
            while (*p == ' ')
                p++;

            char *start = p;
            while (*p && strncmp(p, " bag", 4) != 0) {
                p++;
            }
            int name_len = p - start;
            if (name_len <= 0)
                break;
            if (name_len >= 63)
                name_len = 63;
            char name[64];
            memcpy(name, start, name_len);
            name[name_len] = '\0';
            while (name_len > 0 && name[name_len - 1] == ' ') {
                name[--name_len] = '\0';
            }
            char suffix[200];
            char original_name[64];
            strcpy(original_name, name);
            snprintf(suffix, sizeof(suffix), "-%ld", nb);
            strcat(name, suffix);
            add_link(g1, container, name);
            add_link(g2, original_name, container);
            while (*p && *p != ',')
                p++;
        }
    }
    res1 = parcours(g2,NULL);
    parcours(g1,&res2);
    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
    destruct_graphe(g1);
    destruct_graphe(g2);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday7.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}