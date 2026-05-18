#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../../lib/dynamique_tab.h"

#define HASH_SIZE 8192

typedef struct {
    long long pierre;
    int ind;
} CacheKey;

typedef struct HashNode {
    CacheKey key;
    long long value;
    struct HashNode* next;
} HashNode;

static HashNode* cache[HASH_SIZE] = {NULL};

// Fonction de hachage adaptée pour deux entiers (pierre + ind)
static unsigned int hash(long long pierre, int ind) {
    unsigned long long h = (unsigned long long)pierre;
    h = ((h >> 16) ^ h) * 0x45d9f3b;
    h = ((h >> 16) ^ h) * 0x45d9f3b;
    h = (h >> 16) + ind;
    return h % HASH_SIZE;
}

static long long recuperer_cache(long long pierre, int ind) {
    unsigned int h = hash(pierre, ind);
    HashNode* node = cache[h];
    while (node != NULL) {
        if (node->key.pierre == pierre && node->key.ind == ind) {
            return node->value;
        }
        node = node->next;
    }
    return -1;
}

static void ajouter_cache(long long pierre, int ind, long long valeur) {
    unsigned int h = hash(pierre, ind);
    HashNode* node = malloc(sizeof(HashNode));
    node->key.pierre = pierre;
    node->key.ind = ind;
    node->value = valeur;
    node->next = cache[h];
    cache[h] = node;
}

static void liberer_cache(void) {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* node = cache[i];
        while (node != NULL) {
            HashNode* temp = node;
            node = node->next;
            free(temp);
        }
        cache[i] = NULL;
    }
}

static long long traiter_pierre(long long pierre, int ind, int max_ind) {
    if (ind >= max_ind) {
        return 1;
    }
    if (pierre == 0) {
        return traiter_pierre(1, ind + 1, max_ind);
    }

    long long cache_res = recuperer_cache(pierre, ind);
    if (cache_res != -1) {
        return cache_res;
    }

    long long t = pierre;
    int len = 0;

    while (t) {
        t /= 10;
        len++;
    }

    long long resultat = 0;

    if ((len & 1) == 0) {
        int mid = len / 2;

        long long div = 1;
        for (int i = 0; i < mid; i++) div *= 10;

        long long p1 = pierre / div;
        long long p2 = pierre % div;

        resultat = traiter_pierre(p1, ind + 1, max_ind)
                 + traiter_pierre(p2, ind + 1, max_ind);
    } else {
        resultat = traiter_pierre(pierre * 2024, ind + 1, max_ind);
    }
    ajouter_cache(pierre, ind, resultat);
    return resultat;
}

long long blink(DynamicArray* tab, int num_blink, int max_blink) {
    if (num_blink < 0 || num_blink >= max_blink) {
        return -1;
    }
    unsigned long long n = tab->size;
    long long res = 0;
    for (unsigned long long i = 0; i < n; i++) {
        long long pierre = *(long long*) tab->data[i];
        res += traiter_pierre(pierre, num_blink, max_blink);
    }
    liberer_cache(); 
    return res;
}

int traiter_fichier(FILE* fichier) {
    char* ligne = NULL;
    size_t len = 0;
    ssize_t lu;
    lu = getline(&ligne, &len, fichier);
    if (lu == -1) {
        free(ligne);
        return 1;
    }
    DynamicArray* tab = dynamic_array_create(10,TYPE_LONG_LONG);
    if (tab == NULL) {
        free(ligne);
        return 1;
    }
    char* token = strtok(ligne, " ");
    while (token != NULL) {
        long long nb;
        nb = atoll(token);
        int* ptr_val = malloc(sizeof(int));
        if (ptr_val == NULL) {
            dynamic_array_destroy(tab);
            return 0;
        }
        *ptr_val = nb;
        dynamic_array_push(tab, ptr_val);
        token = strtok(NULL, " ");
    }
    long long r;
    r = blink(tab, 0, 25);
    printf("P1 : %lld\n", r);
    r = blink(tab, 0, 75);
    printf("P2 : %lld\n", r);
    dynamic_array_destroy(tab);
    free(ligne);
    return 0;
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday11.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}