#ifndef GRAPH_H
#define GRAPH_H

#include "dynamique_tab.h"
#include "ldc.h"
#include "dico.h"

typedef struct{
    Dict* dico;
    DynamicArray* link;
} Graphe;

//Initialise le graphe
Graphe* create_graphe(TypeDonnee node_type);

//Affiche pour chaque noeud ses aretes sortantes
void affiche_graphe(Graphe* g);

//Libere la mémoire associé au graphe
void destruct_graphe(Graphe* g);

//Ajouter un noeud
void add_node(Graphe* g, void* key);

//Ajoute l'arète (u->v)
void add_link(Graphe* g, void* u, void* v);
#endif
