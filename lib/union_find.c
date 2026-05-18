// union_find.c
#include <stdlib.h>
#include "union_find.h"

UnionFind* uf_create(int n) {
    UnionFind *uf = malloc(sizeof(UnionFind));
    uf->n = n;
    uf->parent = malloc(n * sizeof(int));
    uf->size   = malloc(n * sizeof(int));
    uf->depth  = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        uf->parent[i] = i;
        uf->size[i]   = 1;
        uf->depth[i]  = -1; // racine
    }
    return uf;
}

void uf_free(UnionFind *uf) {
    if (!uf) return;
    free(uf->parent);
    free(uf->size);
    free(uf->depth);
    free(uf);
}

// Path compression
int uf_find(UnionFind *uf, int x) {
    if (uf->parent[x] != x) {
        int root = uf_find(uf, uf->parent[x]);
        uf->depth[x] = uf->depth[uf->parent[x]] + 1;
        uf->parent[x] = root;
    }
    return uf->parent[x];
}

// Union by size
void uf_union(UnionFind *uf, int a, int b) {
    a = uf_find(uf, a);
    b = uf_find(uf, b);
    if (a == b) return;

    // Toujours attacher le plus petit au plus grand
    if (uf->size[a] < uf->size[b]) {
        int t = a; a = b; b = t;
    }
    uf->parent[b] = a;
    uf->size[a] += uf->size[b];
    uf->depth[b] = 0; // nouveau fils direct de a
}

// Taille du composant contenant x
int uf_size(UnionFind *uf, int x) {
    int root = uf_find(uf, x);
    return uf->size[root];
}

// Profondeur de x (-1 si racine)
int uf_depth(UnionFind *uf, int x) {
    uf_find(uf, x); // met à jour la profondeur
    return uf->depth[x];
}
