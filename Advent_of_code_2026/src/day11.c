#include <stdio.h>
#include <stdlib.h>
#include "../../lib/dynamique_tab.h"

#define OP_ADD 0   // acc + n1
#define OP_SUB 1   // n1 - acc

#define COND_AUCUNE 0
#define COND_INF    1
#define COND_SUP    2 

typedef struct {
    int op;
    int cond;
    long long n1;
    long long n2;
} Ligne;

typedef struct {
    long long lo;
    long long hi;
} Interv;

int antecedents(const Ligne* l, Interv v, Interv res[2]) {
    int n = 0;
    long long blo, bhi, lo, hi;
    if (l->op == OP_ADD) {
        blo = v.lo - l->n1;
        bhi = v.hi - l->n1;
    } else {
        blo = l->n1 - v.hi;
        bhi = l->n1 - v.lo;
    }
    if (l->cond == COND_AUCUNE) {
        res[n].lo = blo;
        res[n].hi = bhi;
        n++;
    } else if (l->cond == COND_INF) {
        hi = bhi;
        if (hi > l->n2 - 1) {
            hi = l->n2 - 1;
        }
        if (blo <= hi) {
            res[n].lo = blo;
            res[n].hi = hi;
            n++;
        }
        lo = v.lo;
        if (lo < l->n2) {
            lo = l->n2;
        }
        if (lo <= v.hi) {
            res[n].lo = lo;
            res[n].hi = v.hi;
            n++;
        }
    } else {
        lo = blo;
        if (lo < l->n2 + 1) {
            lo = l->n2 + 1;
        }
        if (lo <= bhi) {
            res[n].lo = lo;
            res[n].hi = bhi;
            n++;
        }
        hi = v.hi;
        if (hi > l->n2) {
            hi = l->n2;
        }
        if (v.lo <= hi) {
            res[n].lo = v.lo;
            res[n].hi = hi;
            n++;
        }
    }
    return n;
}

int cmp_iv(const void* a, const void* b) {
    long long x = (*(Interv* const*)a)->lo;
    long long y = (*(Interv* const*)b)->lo;
    return (x > y) - (x < y);
}


void fusionner(DynamicArray* a) {
    qsort(a->data, a->size, sizeof(void*), cmp_iv);
    unsigned long long u = 0;
    for (unsigned long long i = 0; i < a->size; i++) {
        Interv* x = a->data[i];
        if (u > 0) {
            Interv* prev = a->data[u - 1];
            if (x->lo <= prev->hi + 1) {
                if (x->hi > prev->hi) {
                    prev->hi = x->hi;
                }
                free(x);
                continue;
            }
        }
        a->data[u] = x;
        u++;
    }
    a->size = u;
}

void remonter_val(DynamicArray* tab, long long val_fin) {
    DynamicArray* courant = dynamic_array_create(10, TYPE_DEFAULT);
    Interv* init = malloc(sizeof(Interv));
    init->lo = val_fin;
    init->hi = val_fin;
    dynamic_array_push(courant, init);
    for (int ind = (int)tab->size - 1; ind >= 0; ind--) {
        Ligne* l = tab->data[ind];
        DynamicArray* suivant = dynamic_array_create(10, TYPE_DEFAULT);
        for (unsigned long long i = 0; i < courant->size; i++) {
            Interv res[2];
            int n = antecedents(l, *(Interv*)courant->data[i], res);
            for (int k = 0; k < n; k++) {
                Interv* p = malloc(sizeof(Interv));
                *p = res[k];
                dynamic_array_push(suivant, p);
            }
        }
        dynamic_array_destroy(courant);
        fusionner(suivant);
        courant = suivant;
    }
    unsigned long long total = 0;
    for (unsigned long long i = 0; i < courant->size; i++) {
        Interv* x = courant->data[i];
        total += (unsigned long long)(x->hi - x->lo + 1);
    }
    printf("P2 : %llu\n", total);
    dynamic_array_destroy(courant);
}

void traiter_fichier(FILE* fichier) {
    char ligne[500];
    DynamicArray* tab = dynamic_array_create(10, TYPE_DEFAULT);
    long long acc = 2026;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        long long n1,n2;
        if (sscanf(ligne, "acc = %lld - acc if acc < %lld", &n1, &n2) == 2) {
            if(acc < n2) {
                acc = n1 - acc;
            }
            Ligne* l = malloc(sizeof(ligne));
            l->cond = 1;
            l->op = 1;
            l->n1 = n1;
            l->n2 = n2;
            dynamic_array_push(tab, l);
        
        }
        else if (sscanf(ligne, "acc = acc + %lld if acc < %lld", &n1, &n2) == 2) {
            if(acc < n2) {
                acc+= n1;
            }
            Ligne* l = malloc(sizeof(ligne));
            l->cond = 1;
            l->op = 0;
            l->n1 = n1;
            l->n2 = n2;
            dynamic_array_push(tab, l);
        }
        else if (sscanf(ligne, "acc = %lld - acc if acc > %lld", &n1, &n2) == 2) {
            if(acc > n2) {
                acc = n1 - acc;
            }
            Ligne* l = malloc(sizeof(ligne));
            l->cond = 2;
            l->op = 1;
            l->n1 = n1;
            l->n2 = n2;
            dynamic_array_push(tab, l);
        }
        else if (sscanf(ligne, "acc = acc + %lld if acc > %lld", &n1, &n2) == 2) {
            if(acc > n2) {
                acc+= n1;
            }
            Ligne* l = malloc(sizeof(ligne));
            l->cond = 2;
            l->op = 0;
            l->n1 = n1;
            l->n2 = n2;
            dynamic_array_push(tab, l);
        }
        else if (sscanf(ligne, "acc =  acc + %lld", &n1) == 1) {
            acc+= n1;
            Ligne* l = malloc(sizeof(ligne));
            l->cond = 0;
            l->op = 0;
            l->n1 = n1;
            dynamic_array_push(tab, l);
        }
        else if (sscanf(ligne, "acc = %lld - acc", &n1) == 1) {
            acc = n1 - acc;
            Ligne* l = malloc(sizeof(ligne));
            l->cond = 0;
            l->op = 1;
            l->n1 = n1;
            dynamic_array_push(tab, l);
        }
    }
    printf("P1 : %lld\n",acc);
    remonter_val(tab,2026);
    dynamic_array_destroy(tab);
}

int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday11.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}