#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include "../lib/union_find.h"

#define K 1000
#define NMAX 2000

typedef struct {
    long x, y, z;
} Point3D;

typedef struct {
    int i, j;
    float dist2;
} Pair;

float dist2_point(const Point3D *a, const Point3D *b) {
    float dx = (float)(a->x - b->x);
    float dy = (float)(a->y - b->y);
    float dz = (float)(a->z - b->z);
    return dx*dx + dy*dy + dz*dz;
}

void insert_pair(Pair best[K], Pair p) {
    if (p.dist2 >= best[K-1].dist2) return;
    int pos = K-1;
    while (pos > 0 && p.dist2 < best[pos-1].dist2) {
        best[pos] = best[pos-1];
        pos--;
    }
    best[pos] = p;
}

int load_points(const char *filename, Point3D **pts_out) {
    FILE *f = fopen(filename, "r");
    if (!f) { fprintf(stderr, "Impossible d'ouvrir %s\n", filename); return -1; }

    Point3D *pts = malloc(NMAX * sizeof(Point3D));
    if (!pts) { fclose(f); fprintf(stderr, "Erreur d'allocation mémoire\n"); return -1; }

    int n = 0, x, y, z;
    while (n < NMAX && fscanf(f, "%d,%d,%d", &x, &y, &z) == 3) {
        pts[n].x = x; pts[n].y = y; pts[n].z = z;
        n++;
    }

    fclose(f);
    *pts_out = pts;
    return n;
}

void compute_CC(Point3D *pts, int n, int CC[NMAX]) {
    Pair best[K];
    for (int i=0; i<K; i++) { best[i].i = best[i].j = -1; best[i].dist2 = FLT_MAX; }

    for (int i=0; i<n; i++)
        for (int j=i+1; j<n; j++)
            insert_pair(best, (Pair){i, j, dist2_point(&pts[i], &pts[j])});

    UnionFind *uf = uf_create(n);
    for (int k=0; k<K; k++) {
        if (best[k].i < 0) break;
        uf_union(uf, best[k].i, best[k].j);
    }

    for (int i=0; i<n; i++) {
        int root = uf_find(uf, i);
        CC[i] = (root == i) ? uf_size(uf, i) : -1;
    }

    uf_free(uf);
}

int cmp_pair(const void *a, const void *b) {
    float da = ((Pair*)a)->dist2;
    float db = ((Pair*)b)->dist2;
    return (da > db) - (da < db);
}

void compute_CC_until_one(Point3D* pts, int n, int CC[NMAX]) {
    int nb_pairs = n*(n-1)/2;
    Pair* pairs = malloc(nb_pairs * sizeof(Pair));
    int idx = 0;
    for (int i=0; i<n; i++)
        for (int j=i+1; j<n; j++)
            pairs[idx++] = (Pair){i, j, dist2_point(&pts[i], &pts[j])};

    qsort(pairs, nb_pairs, sizeof(Pair), cmp_pair);
    UnionFind* uf = uf_create(n);
    int num_CC = n;
    Pair last_pair = {-1, -1, 0.0f};
    for (int k=0; k<nb_pairs; k++) {
        int a = uf_find(uf, pairs[k].i);
        int b = uf_find(uf, pairs[k].j);
        if (a != b) {
            uf_union(uf, a, b);
            last_pair = pairs[k];
            num_CC--;
            if (num_CC == 1) break;
        }
    }
    for (int i=0; i<n; i++) {
        int root = uf_find(uf, i);
        CC[i] = (root == i) ? uf_size(uf, i) : -1;
    }

    printf("2: %ld\n",pts[last_pair.i].x * pts[last_pair.j].x);
    uf_free(uf);
    free(pairs);
}

void top3_CC_select(int n, int CC[NMAX]) {
    int top3[3] = {-1,-1,-1};
    for (int i=0; i<n; i++) {
        int val = CC[i];
        if (val <= 0) continue;

        int min_idx = 0;
        for (int j=1; j<3; j++)
            if (top3[j] < top3[min_idx]) min_idx = j;

        if (val > top3[min_idx])
            top3[min_idx] = val;
    }
    printf("1 : %d\n", top3[0] * top3[1] * top3[2]);
}

int main(void) {
    Point3D *pts;
    int n = load_points("entree/docday8.txt", &pts);
    if (n <= 0) { 
        fprintf(stderr,"Erreur lecture fichier\n"); 
        return 1;
    }
    int CC[NMAX];

    // --- PART 1 ---
    //compute_CC(pts, n, CC);
    //top3_CC_select(n, CC);

    // --- PART 2 ---
    compute_CC_until_one(pts, n, CC);

    free(pts);
    return 0;
}
