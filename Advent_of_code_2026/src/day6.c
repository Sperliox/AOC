#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../../lib/graph.h"

int bfs(Graphe* g, int* num_corner) {
    int n = g->dico->size;
    int* dist = malloc(4 * n * sizeof(int));
    int* file = malloc(n * sizeof(int));
    if (!dist || !file) { free(dist); free(file); return -1; }
    for (int c = 0; c < 4; c++) {
        int* d = dist + c * n;
        for (int i = 0; i < n; i++) d[i] = -1;
        int start = *(int*) get_value(g->dico, &num_corner[c]);
        int tete = 0, queue = 0;
        d[start] = 0;
        file[queue++] = start;
        while (tete < queue) {
            int cur = file[tete++];
            struct ldc* debut = *(struct ldc**) g->link->data[cur];
            struct ldc* l = debut;
            if (!l) continue;
            do {
                int nb = *(int*) get_value(g->dico, l->data);
                if (d[nb] == -1) {
                    d[nb] = d[cur] + 1;
                    file[queue++] = nb;
                }
                l = l->suiv;
            } while (l != debut);
        }
    }
    int best_key = -1, best_max = -1;
    for (int i = 0; i < n; i++) {
        void* key = g->dico->keys->data[i];
        int ind = *(int*) get_value(g->dico, key);
        int mx = 0;
        for (int c = 0; c < 4; c++)
            if (dist[c * n + ind] > mx) mx = dist[c * n + ind];
        if (best_max == -1 || mx < best_max) {
            best_max = mx;
            best_key = *(int*) key;
        }
    }
    free(dist);
    free(file);
    return best_key;
}

int position(Graphe* g, int n, int p[3][2], int coins[4], int* rx, int* ry) {
    int sz = g->dico->size, corner[4], ids[4] = {1, 2, 3, n}, idx[4];
    int* d = malloc(5 * sz * sizeof(int));
    if (!d) return -1;
    int* file = d + 4 * sz;
    for (int i = 0; i < 4; i++) {
        void* vc = get_value(g->dico, &coins[i]);
        void* vb = get_value(g->dico, &ids[i]);
        if (!vc || !vb) { free(d); return -1; }
        corner[i] = *(int*) vc;
        idx[i] = *(int*) vb;
    }
    for (int c = 0; c < 4; c++) {
        int* dist = d + c * sz, t = 0, q = 0;
        for (int i = 0; i < sz; i++) dist[i] = -1;
        dist[corner[c]] = 0;
        file[q++] = corner[c];
        while (t < q) {
            int u = file[t++];
            struct ldc *s = *(struct ldc**) g->link->data[u], *l = s;
            if (!l) continue;
            do {
                int v = *(int*) get_value(g->dico, l->data);
                if (dist[v] < 0) { dist[v] = dist[u] + 1; file[q++] = v; }
                l = l->suiv;
            } while (l != s);
        }
    }
    for (int i = 0; i < 4; i++)
        if (d[idx[i]] < 0) { free(d); return -1; }
    int k = 1;
    for (int j = 2; j < 4; j++) if (d[corner[j]] < d[corner[k]]) k = j;

    int a[4], b[4];
    for (int i = 0; i < 4; i++) {
        int x = d[idx[i]] - d[idx[0]];
        int y = d[k * sz + idx[i]] - d[k * sz + idx[0]];
        a[i] = (x - y) / 2;
        b[i] = (x + y) / 2;
    }
    int ret = -1;
    for (int t = 0; t < 8 && ret < 0; t++) {
        int X[4], Y[4];
        for (int i = 0; i < 4; i++) {
            X[i] = (t & 2 ? -1 : 1) * (t & 1 ? b[i] : a[i]);
            Y[i] = (t & 4 ? -1 : 1) * (t & 1 ? a[i] : b[i]);
        }
        if (X[1] == p[1][0] - p[0][0] && Y[1] == p[1][1] - p[0][1] &&
            X[2] == p[2][0] - p[0][0] && Y[2] == p[2][1] - p[0][1]) {
            *rx = p[0][0] + X[3];
            *ry = p[0][1] + Y[3];
            ret = 0;
        }
    }
    free(d);
    return ret;
}

void traiter_fichier(FILE* fichier) {
    char ligne[1024];
    Graphe* g = create_graphe(TYPE_INT); 
    if (!g) return;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\r\n")] = '\0';
        char* fin = NULL;
        int u = (int) strtol(ligne, &fin, 10);
        if (*fin == '\0') continue;
        char* liste = fin + 1;        
        for (char* tok = strtok(liste, ","); tok != NULL; tok = strtok(NULL, ",")) {
            char* fin_tok = NULL;
            int v = (int) strtol(tok, &fin_tok, 10);
            add_link(g, &u, &v);                   
            add_link(g, &v, &u);
        }
    }
    int nb_corner =0;
    int num_corner[4];
    for (int i = 0; i < g->dico->size; i++) {
        void* key = g->dico->keys->data[i];
        int ind = *(int*) get_value(g->dico, key) ;
        if(ldc_taille(*(struct ldc**) g->link->data[ind]) == 2) {
            num_corner[nb_corner++] = *(int*) key;            
        }
    }
    int n1 = bfs(g, num_corner);
    printf("P1 : %d\n",n1);
    int p[3][2] = {{47,30},{29,59},{56,35}};
    int x,y;
    position(g, 2026, p, num_corner, &x, &y);
    printf("P2 : %d,%d\n",x,y);
    destruct_graphe(g);
}



int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday6.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}