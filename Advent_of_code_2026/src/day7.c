#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../../lib/dynamique_tab.h"

#define NOM_MAX 50

typedef struct {
    int type;          // 0 : coord, 1 : from, 2 : between
    int a, b, c;       //a,b and c are the point in the relation
    double rx, ry;  // coord if type ==0; relation if type ==1
} Eq;

int trouver_id(DynamicArray* noms, const char* nom, int ajout) {
    for (unsigned long long i = 0; i < noms->size; i++)
        if (strcmp((char*) noms->data[i], nom) == 0) return (int) i;
    if (!ajout) return -1;
    dynamic_array_push(noms, strdup(nom));
    return (int) (noms->size - 1);
}

int gauss_jordan(double** A, int n, int m, int* pivrow) {
    int r = 0; 
    for (int j = 0; j < m && r < n; j++) {  
        int k = r;
        for (int i = r + 1; i < n; i++)
            if (fabs(A[i][j]) > fabs(A[k][j])) k = i;

        if (fabs(A[k][j]) > 1e-9) {
            double p = A[k][j];
            for (int l = j; l < m; l++) A[k][l] /= p;
            if (k != r) {
                double* tmp = A[k]; A[k] = A[r]; A[r] = tmp;
            }
            for (int i = 0; i < n; i++) {
                if (i != r) {
                    double f = A[i][j];
                    for (int l = j; l < m; l++)
                        A[i][l] -= f * A[r][l];
                }
            }
            pivrow[j] = r;
            r = r + 1;
        }
    }
    return r;
}

void traiter_fichier(FILE* fichier) {
    char ligne[500];
    DynamicArray* noms = dynamic_array_create(64, TYPE_STRING);
    DynamicArray* eqs = dynamic_array_create(256, TYPE_DEFAULT);

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        char p[NOM_MAX], q[NOM_MAX], s[NOM_MAX];
        int x, y;
        Eq* e = calloc(1, sizeof(Eq));
        if (sscanf(ligne, "%49s is %d,%d from %49s", p, &x, &y, q) == 4) {
            e->type = 1;
            e->rx = x;
            e->ry = y;
            e->a = trouver_id(noms, p, 1);
            e->b = trouver_id(noms, q, 1);
        }
        else if (sscanf(ligne, "%49s is at %d,%d", p, &x, &y) == 3) {
            e->type = 0;
            e->rx = x;
            e->ry = y;
            e->a = trouver_id(noms, p, 1);
        }
        else if (sscanf(ligne, "%49s is between %49s and %49s", p, q, s) == 3) {
            e->type = 2;
            e->a = trouver_id(noms, p, 1);
            e->b = trouver_id(noms, q, 1);
            e->c = trouver_id(noms, s, 1);
        }
        else {
            free(e);
            continue;
        }
        dynamic_array_push(eqs, e);
    }

    int n = (int) noms->size;
    int m = (int) eqs->size;

    double** R = malloc((size_t)m * sizeof(double*));
    for (int i = 0; i < m; i++) {
        R[i] = calloc((size_t)(n + 2), sizeof(double));
        Eq* e = (Eq*) eqs->data[i];
        if (e->type == 0) {
            R[i][e->a] += 1;
            R[i][n] = e->rx;
            R[i][n + 1] = e->ry;
        } else if (e->type == 1) {
            R[i][e->a] += 1;
            R[i][e->b] -= 1;
            R[i][n] = e->rx;
            R[i][n + 1] = e->ry;
        } else {
            R[i][e->a] += 2;
            R[i][e->b] -= 1;
            R[i][e->c] -= 1;
        }
    }

    int* pivrow = malloc((size_t)(n+2) * sizeof(int));
    gauss_jordan(R, m, n+2, pivrow);
    int id = trouver_id(noms, "SHOVEL", 0);
    printf("P1 %ld,%ld\n", lround(R[pivrow[id]][n]), lround(R[pivrow[id]][n + 1]));
    id = trouver_id(noms, "X", 0);
    printf("P2 %ld,%ld\n", lround(R[pivrow[id]][n]), lround(R[pivrow[id]][n + 1]));

    for (int i = 0; i < m; i++) {
        free(R[i]);
    }
    free(R);
    free(pivrow);
    dynamic_array_destroy(eqs);
    dynamic_array_destroy(noms);
}

int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday7.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}