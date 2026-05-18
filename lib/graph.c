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

void destruct_graphe(Graphe* g) {
    if (!g) return;
    dynamic_array_destroy(g->link);
    destruct_dico(g->dico);
    free(g);
}

void add_node(Graphe* g, void* key) {
    if (!g || !key) return;
    int* ptr_val = malloc(sizeof(int));
    if (!ptr_val) {
        destruct_graphe(g);
        return;
    }

    *ptr_val = (int)g->dico->size;
    add_values(g->dico, key, ptr_val);
    dynamic_array_push(g->link, NULL);
}

void add_link(Graphe* g, void* u, void* v) {
    if (!g || !u || !v) return;
    void* val_u = get_value(g->dico, u);
    if (!val_u) {
        add_node(g, u);
        val_u = get_value(g->dico, u);
    }
    if(!get_value(g->dico, v)) {
        add_node(g, v);
    }
    int ind_u = *(int*)val_u;
    char* v_copy = strdup((char*)v);
    ldc_insere_fin((struct ldc**)&g->link->data[ind_u], v_copy);
}

void affiche_graphe(Graphe* g) {
    if (!g) return;
    for (int i = 0; i < g->dico->size; i++) {
        void* key = g->dico->keys->data[i];
        affiche(key, g->dico->type_keys);
        printf(" : ");
        ldc_affiche(g->link->data[i], g->dico->type_keys);
    }
}