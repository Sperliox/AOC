// union_find.h
#ifndef UNION_FIND_H
#define UNION_FIND_H

typedef struct {
    int *parent;   // parent[i] = parent du noeud i
    int *size;     // size[i] = taille du composant (pour la racine)
    int *depth;    // depth[i] = profondeur dans l'arbre (-1 pour racine)
    int n;
} UnionFind;

UnionFind* uf_create(int n);
void uf_free(UnionFind *uf);
int uf_find(UnionFind *uf, int x);
void uf_union(UnionFind *uf, int a, int b);
int uf_size(UnionFind *uf, int x);   // taille du composant contenant x
int uf_depth(UnionFind *uf, int x);  // profondeur de x (-1 si racine)

#endif
