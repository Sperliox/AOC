#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>  
#include "ldc.h"
#include "type.h"

void ldc_insere_fin(struct ldc** pl, void *data) {
    struct ldc* new_maill = malloc(sizeof(struct ldc));
    new_maill->data = data;
    if (*pl == NULL) {
        new_maill->prev = new_maill;
        new_maill->suiv = new_maill;
        *pl = new_maill;
    } else {
        new_maill->suiv = *pl;
        new_maill->prev = (*pl)->prev;
        (*pl)->prev->suiv = new_maill;
        (*pl)->prev = new_maill;
    }
}

void ldc_affiche(struct ldc* l, int type) {
    if (l == NULL) {
        printf("Liste Vide\n");
        return;
    }

    struct ldc* tete = l;
    do {
        affiche(l->data, type);
        printf(" -> ");
        l = l->suiv;
    } while (l != tete);

    printf("END\n");
}

uint32_t ldc_taille(struct ldc* l) {
    if (l == NULL) {
        return 0;
    }
    struct ldc* tete = l;
    uint32_t cpt = 1;
    l = l->suiv;
    while (l != tete) {
        cpt++;
        l = l->suiv;
    }
    return cpt;
}

struct ldc* ldc_recupere_nieme(struct ldc* e, uint32_t n) {
    if (e == NULL) {
        return NULL;
    }

    uint32_t taille = ldc_taille(e);
    if (n >= taille) {
        return NULL;
    }

    uint32_t pos_ap = 0;
    while (pos_ap < n) {
        pos_ap++;
        e = e->suiv;
    }
    return e;
}

void ldc_supprime(struct ldc** pl, struct ldc* e) {
    if (!pl || !*pl || !e) return;
    free(e->data);
    if (e->suiv == e) {
        *pl = NULL;
        free(e);
        return;
    }
    if (e == *pl) {
        *pl = e->suiv;
    }
    e->prev->suiv = e->suiv;
    e->suiv->prev = e->prev;
    free(e);
}

void ldc_libere(struct ldc* l) {
    if (l == NULL) return;

    struct ldc* courant = l;
    struct ldc* suivant = NULL;

    do {
        suivant = courant->suiv;
        if (courant->data != NULL) {
            free(courant->data);
            courant->data = NULL;
        }
        struct ldc* a_liberer = courant;
        courant = suivant;
        free(a_liberer);
    } while (courant != l);
}