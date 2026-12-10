#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../lib/grid.h"
#include "../../lib/dynamique_tab.h"
#include "../../lib/hash.h"

typedef struct {
    int x;
    int y;
}Point;

#define INACCESSIBLE 1000000000LL

DynamicArray* chercher_sym(Grid* g, char c) {
    DynamicArray* tab = dynamic_array_create(10, TYPE_DEFAULT);
    for(int i=0; i<g->rows; i++) {
        for(int j=0; j<g->cols; j++) {
            if(g->cells[i][j] == c) {
                Point* p = malloc(sizeof(Point));
                p->x = i;
                p->y = j;
                dynamic_array_push(tab, p);
            }
        }
    }
    return tab;
}


typedef struct {
    int* pos;       /* positions des k robots (indices de cases) */
    int g, f;
} HNode;
 
typedef struct {
    HNode* a;
    size_t size, cap;
} Heap;
 
int hnode_less(const HNode* x, const HNode* y) {
    if (x->f != y->f) return x->f < y->f;
    return x->g > y->g;
}
 
void heap_push(Heap* h, HNode n) {
    if (h->size == h->cap) {
        h->cap = h->cap ? h->cap * 2 : 1024;
        h->a = realloc(h->a, h->cap * sizeof(HNode));
    }
    size_t i = h->size++;
    h->a[i] = n;
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (!hnode_less(&h->a[i], &h->a[p])) break;
        HNode t = h->a[i]; h->a[i] = h->a[p]; h->a[p] = t;
        i = p;
    }
}
 
HNode heap_pop(Heap* h) {
    HNode top = h->a[0];
    h->a[0] = h->a[--h->size];
    size_t i = 0;
    for (;;) {
        size_t l = 2 * i + 1, r = l + 1, m = i;
        if (l < h->size && hnode_less(&h->a[l], &h->a[m])) m = l;
        if (r < h->size && hnode_less(&h->a[r], &h->a[m])) m = r;
        if (m == i) break;
        HNode t = h->a[i]; h->a[i] = h->a[m]; h->a[m] = t;
        i = m;
    }
    return top;
}

int heuristique(const int* pos, int k, const int* hmin) {
    int m = 0;
    for (int i = 0; i < k; i++) {
        if (hmin[pos[i]] > m) m = hmin[pos[i]];
    }
    return m;
}
 
long long traiter_grille2(Grid* g) {
    DynamicArray* robots = chercher_sym(g, '@');
    DynamicArray* fins = chercher_sym(g, 'S');
    int k = (int)robots->size;
    int n = g->rows * g->cols;
    long long result = -1;
    if (k != (int)fins->size) {
        dynamic_array_destroy(robots);
        dynamic_array_destroy(fins);
        return -1;
    }
    int* hmin = malloc(n * sizeof(int));
    char* isfin = calloc(n, 1);
    for (int x = 0; x < g->rows; x++) {
        for (int y = 0; y < g->cols; y++) {
            int best = INT_MAX;
            for (int j = 0; j < k; j++) {
                Point* f = fins->data[j];
                int d = abs(x - f->x) + abs(y - f->y);
                if (d < best) best = d;
            }
            hmin[x * g->cols + y] = best;
        }
    }
    for (int j = 0; j < k; j++) {
        Point* f = fins->data[j];
        isfin[f->x * g->cols + f->y] = 1;
    }
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    HashTable* ht = ht_new(TYPE_DEFAULT, TYPE_INT, k * sizeof(int));
    Heap heap = {0};
    int* mark = calloc(n, sizeof(int));
    int stamp = 0;
    int* nxt = malloc(k * sizeof(int));
    int* start = malloc(k * sizeof(int));
    for (int i = 0; i < k; i++) {
        Point* r = robots->data[i];
        start[i] = r->x * g->cols + r->y;
    }
    int zero = 0;
    ht_insert(ht, start, &zero);
    heap_push(&heap, (HNode){start, 0, heuristique(start, k, hmin)
    });

    while (heap.size > 0) {
        HNode cur = heap_pop(&heap);
        int* pos = cur.pos;
        int* gp = ht_search(ht, pos);
        if (gp && cur.g > *gp) {
            free(pos);
            continue;
        }
        stamp++;
        int ok = 1;
        for (int i = 0; i < k && ok; i++) {
            if (!isfin[pos[i]] || mark[pos[i]] == stamp)
                ok = 0;
            else
                mark[pos[i]] = stamp;
        }
        if (ok) {
            result = cur.g;
            free(pos);
            break;
        }
        for (int d = 0; d < 4; d++) {
            for (int i = 0; i < k; i++) {
                int nx = pos[i] / g->cols + dx[d];
                int ny = pos[i] % g->cols + dy[d];
                if (nx < 0 || nx >= g->rows ||
                    ny < 0 || ny >= g->cols ||
                    g->cells[nx][ny] == '#') {
                    nxt[i] = pos[i];
                } else {
                    nxt[i] = nx * g->cols + ny;
                }
            }
            int ng = cur.g + 1;
            int* old = ht_search(ht, nxt);
            if (!old || ng < *old) {
                if (!ht_insert(ht, nxt, &ng))
                    continue;
                int* copy = malloc(k * sizeof(int));
                memcpy(copy, nxt, k * sizeof(int));
                heap_push(&heap, (HNode){ copy, ng, ng + heuristique(copy, k, hmin)
                });
            }
        }
        free(pos);
    }
    for (size_t i = 0; i < heap.size; i++)
        free(heap.a[i].pos);
    free(heap.a);
    ht_del_hash_table(ht);
    free(mark);
    free(nxt);
    free(hmin);
    free(isfin);
    dynamic_array_destroy(robots);
    dynamic_array_destroy(fins);
    return result;
}

void bfs(Grid* g, Point* s, int* dist, int* queue) {
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    for (int i = 0; i < g->rows * g->cols; i++) {
        dist[i] = -1;
    }
    int head = 0;
    int tail = 1;
    queue[0] = s->x * g->cols + s->y;
    dist[queue[0]] = 0;
    while (head < tail) {
        int cur = queue[head];
        head++;
        for (int d = 0; d < 4; d++) {
            int nx = cur / g->cols + dx[d];
            int ny = cur % g->cols + dy[d];
            if (nx < 0 || nx >= g->rows || ny < 0 || ny >= g->cols) {
                continue;
            }
            int nidx = nx * g->cols + ny;
            if (g->cells[nx][ny] == '#' || dist[nidx] != -1) {
                continue;
            }
            dist[nidx] = dist[cur] + 1;
            queue[tail] = nidx;
            tail++;
        }
    }
}

long long traiter_grille(Grid* g) {
    DynamicArray* robots = chercher_sym(g, '@');
    DynamicArray* fins = chercher_sym(g, 'S');
    int k = (int)robots->size;
    int w = k + 1;
    int* dist = malloc(g->rows * g->cols * sizeof(int));
    int* queue = malloc(g->rows * g->cols * sizeof(int));
    long long* a = calloc(w * w, sizeof(long long));
    for (int i = 1; i <= k; i++) {
        bfs(g, robots->data[i - 1], dist, queue);
        for (int j = 1; j <= k; j++) {
            Point* f = fins->data[j - 1];
            int d = dist[f->x * g->cols + f->y];
            a[i * w + j] = (d == -1) ? INACCESSIBLE : d;
        }
    }
    long long* u = calloc(w, sizeof(long long));
    long long* v = calloc(w, sizeof(long long));
    long long* minv = malloc(w * sizeof(long long));
    int* p = calloc(w, sizeof(int));
    int* way = calloc(w, sizeof(int));
    int* used = malloc(w * sizeof(int));
    for (int i = 1; i <= k; i++) {
        p[0] = i;
        int j0 = 0;
        for (int j = 0; j <= k; j++) {
            minv[j] = -1;
            used[j] = 0;
        }
        while (p[j0] != 0) {
            used[j0] = 1;
            int i0 = p[j0];
            int j1 = 0;
            long long delta = -1;
            for (int j = 1; j <= k; j++) {
                if (used[j]) {
                    continue;
                }
                long long cur = a[i0 * w + j] - u[i0] - v[j];
                if (minv[j] == -1 || cur < minv[j]) {
                    minv[j] = cur;
                    way[j] = j0;
                }
                if (delta == -1 || minv[j] < delta) {
                    delta = minv[j];
                    j1 = j;
                }
            }
            for (int j = 0; j <= k; j++) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        }
        while (j0 != 0) {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        }
    }
    long long total = 0;
    for (int j = 1; j <= k; j++) {
        total += a[p[j] * w + j];
    }
    free(dist);
    free(queue);
    free(a);
    free(u);
    free(v);
    free(minv);
    free(p);
    free(way);
    free(used);
    dynamic_array_destroy(robots);
    dynamic_array_destroy(fins);
    return total;
}


void traiter_fichier(FILE* fichier) {
    char *line = NULL;
    size_t len = 0;
    ssize_t n;
    FILE *output = NULL;
    char filename[50];
    int i = 0;
    while ((n = getline(&line, &len, fichier)) != -1) {
        if (strspn(line, "\r\n") == (size_t)n) {
            if (output) {
                fclose(output);
                output = NULL;
            }
            continue;
        }
        if (!output) {
            snprintf(filename, sizeof(filename), "output_%d.txt", i++);
            output = fopen(filename, "w");
            if (!output) {
                return;
            }
        }
        fputs(line, output);
    }

    if (output) {
        fclose(output);
    }
    free(line);
    long long res = 1;
    long long res2 =1;
    Grid* g;
    for (int j = 0; j < i; j++) {
        snprintf(filename, sizeof(filename), "output_%d.txt", j);
        FILE* f = fopen(filename, "r");
        g = grid_load(f);
        res*= traiter_grille(g);
        res2*= traiter_grille2(g);
        grid_free(g);
        fclose(f);
        remove(filename);
    }
    printf("P1 : %lld\n",res);
    printf("P2 : %lld\n",res2);
}

int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday10.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}

