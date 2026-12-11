#include <stdio.h>
#include <stdlib.h>
#include "../../lib/grid.h"
#include "../../lib/dynamique_tab.h"
#include "../../lib/ldc.h"

void retirer_symboles(ldc** pl, const char* interdits) {
    uint32_t i = 0;
    while (i < ldc_taille(*pl)) {
        ldc* e = ldc_recupere_nieme(*pl, i);
        char* s = (char*)e->data;
        if (strchr(interdits, s[0]) != NULL) {
            ldc_supprime(pl, e);
        } else {
            i++;
        }
    }
}

int boucle(DynamicArray** tab, Grid* g) {
    static const char* O[4] = {"JL|", "L-F", "|7F", "J-7"};
    int n = g->rows * g->cols;
    int total = 0;
    for (int i = 0; i < g->rows; i++) {
        for (int j = 0; j < g->cols; j++) {
            if (g->cells[i][j] != '#') {
                total++;
            }
        }
    }
    int* p = malloc(2 * n * sizeof(int));
    if (!p) {
        return 1;
    }
    int* sz = p + n;
    for (int x = 0; x < n; x++) {
        p[x] = x;
        sz[x] = 1;
    }
    for (int i = 0; i < g->rows; i++) {
        for (int j = 0; j < g->cols; j++) {
            if (g->cells[i][j] == '#') {
                continue;
            }
            ldc* l = *(ldc**)tab[i]->data[j];
            if (ldc_taille(l) != 1) {
                continue;
            }
            char c = ((char*)l->data)[0];
            for (int d = 1; d <= 2; d++) {
                int ni = i + (d == 2);
                int nj = j + (d == 1);
                if (ni >= g->rows || nj >= g->cols) {
                    continue;
                }
                if (g->cells[ni][nj] == '#') {
                    continue;
                }
                ldc* m = *(ldc**)tab[ni]->data[nj];
                if (ldc_taille(m) != 1) {
                    continue;
                }
                char cn = ((char*)m->data)[0];
                if (strchr(O[d], c) == NULL) {
                    continue;
                }
                if (strchr(O[(d + 2) % 4], cn) == NULL) {
                    continue;
                }
                int a = i * g->cols + j;
                while (p[a] != a) {
                    p[a] = p[p[a]];
                    a = p[a];
                }
                int b = ni * g->cols + nj;
                while (p[b] != b) {
                    p[b] = p[p[b]];
                    b = p[b];
                }

                if (a == b) {
                    if (sz[a] < total) {
                        free(p);
                        return 0;
                    }
                } else {
                    p[a] = b;
                    sz[b] += sz[a];
                }
            }
        }
    }

    free(p);
    return 1;
}

int resoudre(DynamicArray** tab, Grid* g) {
    int modifie = 0;
    for (int i = 0; i < g->rows; i++) {
        for (int j = 0; j < g->cols; j++) {
            ldc** l = (ldc**)tab[i]->data[j];
            if (ldc_taille(*l) == 1) {
                continue;
            }
            uint32_t avant = ldc_taille(*l);
            int haut   = (i == 0)           || g->cells[i-1][j] == '#';
            int bas    = (i == g->rows - 1) || g->cells[i+1][j] == '#';
            int gauche = (j == 0)           || g->cells[i][j-1] == '#';
            int droite = (j == g->cols - 1) || g->cells[i][j+1] == '#';
            if (haut)   retirer_symboles(l, "|JL");
            if (gauche) retirer_symboles(l, "-J7");
            if (bas)    retirer_symboles(l, "|F7");
            if (droite) retirer_symboles(l, "L-F");
            if (i > 0) {
                ldc** v = (ldc**)tab[i-1]->data[j];
                if (ldc_taille(*v) == 1) {
                    if (strchr("|7F", ((char*)(*v)->data)[0]))
                        retirer_symboles(l, "7F-");
                    else
                        retirer_symboles(l, "|JL");
                }
            }
            if (j > 0) {
                ldc** v = (ldc**)tab[i]->data[j-1];
                if (ldc_taille(*v) == 1) {
                    if (strchr("F-L", ((char*)(*v)->data)[0]))
                        retirer_symboles(l, "|FL");
                    else
                        retirer_symboles(l, "-J7");
                }
            }
            if (j < g->cols - 1) {
                ldc** v = (ldc**)tab[i]->data[j+1];
                if (ldc_taille(*v) == 1) {
                    if (strchr("-7J", ((char*)(*v)->data)[0]))
                        retirer_symboles(l, "|7J");
                    else
                        retirer_symboles(l, "L-F");
                }
            }
            if (i < g->rows - 1) {
                ldc** v = (ldc**)tab[i+1]->data[j];
                if (ldc_taille(*v) == 1) {
                    if (strchr("JL|", ((char*)(*v)->data)[0]))
                        retirer_symboles(l, "-JL");
                    else
                        retirer_symboles(l, "|F7");
                }
            }
            if (ldc_taille(*l) != avant) {
                modifie = 1;
            }
        }
    }
    return modifie;
}

int backtrack(DynamicArray** tab, Grid* g) {
    const char* SYM = "JL-|7F";
    int n = g->rows * g->cols;

    int ci = -1, cj = -1;
    uint32_t best = 7;
    for (int i = 0; i < g->rows; i++) {
        for (int j = 0; j < g->cols; j++) {
            if (g->cells[i][j] == '#') continue;
            uint32_t t = ldc_taille(*(ldc**)tab[i]->data[j]);
            if (t == 0) return 0;
            if (t > 1 && t < best) {
                best = t;
                ci = i;
                cj = j;
            }
        }
    }
    if (ci < 0) return 1;
    uint8_t* snap = calloc(n, sizeof(uint8_t));
    if (!snap) return 0;
    for (int i = 0; i < g->rows; i++) {
        for (int j = 0; j < g->cols; j++) {
            ldc* l = *(ldc**)tab[i]->data[j];
            for (uint32_t k = 0; k < ldc_taille(l); k++) {
                char c = ((char*)ldc_recupere_nieme(l, k)->data)[0];
                const char* p = strchr(SYM, c);
                if (p && c != '\0') snap[i * g->cols + j] |= (uint8_t)(1u << (p - SYM));
            }
        }
    }
    for (int b = 0; b < 6; b++) {
        if (!(snap[ci * g->cols + cj] & (1u << b))) continue;
        ldc** l = (ldc**)tab[ci]->data[cj];
        uint32_t k = 0;
        while (k < ldc_taille(*l)) {
            ldc* e = ldc_recupere_nieme(*l, k);
            if (((char*)e->data)[0] != SYM[b]) {
                ldc_supprime(l, e);
            } else {
                k++;
            }
        }
        int test = -1;
        while (resoudre(tab, g));
        for (int i = 0; i < g->rows; i++) {
            for (int j = 0; j < g->cols; j++) {
                if (g->cells[i][j] != '#' && ldc_taille(*(ldc**)tab[i]->data[j]) == 0){
                    test = 0;
                    break;
                }
            }
            if(test != -1) {
                break;
            }
        }
        if(test == -1) {
            test = boucle(tab, g);
        }
        if (test && backtrack(tab, g)) {
            free(snap);
            return 1;
        }
        for (int i = 0; i < g->rows; i++) {
            for (int j = 0; j < g->cols; j++) {
                if (g->cells[i][j] == '#') continue;
                ldc** m = (ldc**)tab[i]->data[j];
                while (ldc_taille(*m) > 0) {
                    ldc_supprime(m, *m);
                }
                for (int s = 0; s < 6; s++) {
                    if (snap[i * g->cols + j] & (1u << s)) {
                        char* c = malloc(2);
                        if (!c) {
                            free(snap);
                            return 0;
                        }
                        c[0] = SYM[s];
                        c[1] = '\0';
                        ldc_insere_fin(m, c);
                    }
                }
            }
        }
    }
    free(snap);
    return 0;
}

unsigned long long cout(DynamicArray** tab, int rows, int cols) {
    unsigned long long total = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            ldc** l = (ldc**)tab[i]->data[j];
            if (ldc_taille(*l) != 1) {
                continue;
            }
            unsigned long long c = 1 + i + j * 1000;
            unsigned long long coef = 0;
            switch (((char*)(*l)->data)[0]) {
                case '|': coef = 2;  break;
                case '-': coef = 3;  break;
                case 'J': coef = 13; break;
                case 'L': coef = 11; break;
                case '7': coef = 7;  break;
                case 'F': coef = 5;  break;
                default:  coef = 0;  break;
            }
            total += coef * c;
        }
    }
    return total;
}

void traiter_fichier(FILE* fichier){
    static const char* symboles[] = {"J", "L", "-", "|", "7", "F"};
    const int nb_symboles = sizeof(symboles) / sizeof(symboles[0]);
    Grid* g = grid_load(fichier);
    DynamicArray** tab = malloc(g->rows * sizeof(DynamicArray*));
    for (int i = 0; i < g->rows; i++) {
        tab[i] = dynamic_array_create(10, TYPE_LDC);
        for (int j = 0; j < g->cols; j++) {
            ldc** l = malloc(sizeof(ldc*));
            *l = NULL;
            dynamic_array_push(tab[i], l);
            if (g->cells[i][j] != '.') {
                char* c = malloc(2);
                c[0] = g->cells[i][j];
                c[1] = '\0';
                ldc_insere_fin((ldc**)tab[i]->data[j], c);
            }
            else {
                for (int k = 0; k < nb_symboles; k++) {
                    char* s = malloc(2);
                    s[0] = symboles[k][0];
                    s[1] = '\0';
                    ldc_insere_fin((ldc**)tab[i]->data[j], s);
                }
            }
        }
    }
    while(resoudre(tab, g));
    unsigned long long n = cout(tab,g->rows, g->cols);
    printf("P1 : %llu\n",n);
    backtrack(tab, g);
    n = cout(tab,g->rows, g->cols);
    printf("P2 : %llu\n",n);
    for (int i = 0; i < g->rows; i++) {
        dynamic_array_destroy(tab[i]);
    }
    free(tab);
    grid_free(g);
}


int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday9.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}