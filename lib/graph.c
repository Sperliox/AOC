#include "graph.h"
#include "dico.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Graphe* create_graphe(TypeDonnee node_type) {
    Graphe* g = malloc(sizeof(Graphe));
    if (!g) return NULL;

    g->dico = create_dico(node_type, TYPE_INT);
    g->link = dynamic_array_create(10, TYPE_LDC);

    if (!g->dico || !g->link) {
        if (g->dico) destruct_dico(g->dico);
        if (g->link) dynamic_array_destroy(g->link);
        free(g);
        return NULL;
    }

    return g;
}

static void* copie_cle(TypeDonnee type, void* key) {
    void* c = NULL;
    switch (type) {
        case TYPE_INT:
            c = malloc(sizeof(int));
            if (c) *(int*)c = *(int*)key;
            break;
        case TYPE_LONG:
            c = malloc(sizeof(long));
            if (c) *(long*)c = *(long*)key;
            break;
        case TYPE_LONG_LONG:
            c = malloc(sizeof(long long));
            if (c) *(long long*)c = *(long long*)key;
            break;
        case TYPE_STRING:
            c = strdup((char*)key);
            break;
        default:
            break;
    }
    return c;
}

void destruct_graphe(Graphe* g) {
    if (!g) return;
    dynamic_array_destroy(g->link);
    destruct_dico(g->dico);
    free(g);
}

void add_node(Graphe* g, void* key) {
    if (!g || !key) return;
    if (get_value(g->dico, key) != NULL) return;
    int* ptr_val = malloc(sizeof(int));
    if (!ptr_val) return;
    *ptr_val = g->dico->size;
    char* key_copy = copie_cle(g->dico->type_keys, key);
    if (!key_copy) {
        free(ptr_val);
        return;
    }
    struct ldc** liste = malloc(sizeof(struct ldc*));
    if(!liste) {
        free(ptr_val);
        free(key_copy);
    }
    *liste = NULL;
    add_values(g->dico, key_copy, ptr_val);
    dynamic_array_push(g->link, liste);
}

void add_link(Graphe* g, void* u, void* v) {
    if (!g || !u || !v) return;

    void* val_u = get_value(g->dico, u);
    if (!val_u) {
        add_node(g, u);
        val_u = get_value(g->dico, u);
    }
    if (!get_value(g->dico, v)) {
        add_node(g, v);
    }

    int ind_u = *(int*)val_u;
    void* v_copy = copie_cle(g->dico->type_keys, v);
    if (!v_copy) return;
    ldc_insere_fin((struct ldc**)g->link->data[ind_u], v_copy);
}

void affiche_graphe(Graphe* g) {
    if (!g) return;
    for (int i = 0; i < g->dico->size; i++) {
        void* key = g->dico->keys->data[i];
        int ind = *(int*) get_value(g->dico, key) ;
        affiche(key, g->dico->type_keys);
        printf(" : ");
        ldc_affiche(*(struct ldc**) g->link->data[ind], g->dico->type_keys);
    }
}

