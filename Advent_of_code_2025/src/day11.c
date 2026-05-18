#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char* value;
    struct Node* next;
} Node;

typedef struct Entry {
    char* key;
    Node* values;
    struct Entry* next;
} Entry;


typedef struct Memo {
    const char* key;
    unsigned long long value;
    struct Memo* next;
} Memo;

unsigned long long* memo_get(Memo* memo, const char* key) {
    for (; memo; memo = memo->next)
        if (strcmp(memo->key, key) == 0)
            return &memo->value;
    return NULL;
}

void memo_set(Memo** memo, const char* key, unsigned long long value) {
    Memo* m = malloc(sizeof(Memo));
    m->key = key;
    m->value = value;
    m->next = *memo;
    *memo = m;
}


void free_memo(Memo* memo) {
    while (memo) {
        Memo* next = memo->next;
        free(memo);
        memo = next;
    }
}


void free_dict(Entry* dict) {
    while (dict) {
        Entry *next = dict->next;
        free(dict->key);
        Node *v = dict->values;
        while (v) {
            Node *vn = v->next;
            free(v->value);
            free(v);
            v = vn;
        }
        free(dict);
        dict = next;
    }
}

Node* add_value(Node* list, const char* val) {
    Node *n = malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(1); }
    n->value = strdup(val);
    n->next = list;
    return n;
}

Entry* add_entry(Entry* dict, const char *key) {
    Entry *e = malloc(sizeof(Entry));
    if (!e) { perror("malloc"); exit(1); }
    e->key = strdup(key);
    e->values = NULL;
    e->next = dict;
    return e;
}

Entry* find_entry(Entry* dict, const char* key) {
    for (; dict != NULL; dict = dict->next)
        if (strcmp(dict->key, key) == 0)
            return dict;
    return NULL;
}



unsigned long long compter_chemins(Entry* dict,const char* start,const char* arrive,char** visite,int nb_visite,Memo** memo) {
    if (strcmp(start, arrive) == 0)
        return 1;
    for (int i = 0; i < nb_visite; i++)
        if (strcmp(visite[i], start) == 0)
            return 0;
    unsigned long long* cached = memo_get(*memo, start);
    if (cached)
        return *cached;
    visite[nb_visite] = (char*)start;
    nb_visite++;
    Entry* e = find_entry(dict, start);
    if (!e)
        return 0;
    unsigned long long total = 0;
    for (Node* v = e->values; v != NULL; v = v->next) {
        total += compter_chemins(dict, v->value, arrive, visite, nb_visite, memo);
    }
    memo_set(memo, start, total);

    return total;
}



unsigned long long parcourir_dico(Entry* dict, const char* depart,const char* arrive) {
    char *visite[256];
    Memo* memo = NULL;
    unsigned long long val = compter_chemins(dict, depart,arrive, visite, 0,&memo);
    free_memo(memo);
    return val;
}


void traiter_fichier(FILE* f) {
    Entry *dict = NULL;
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\n")] = 0;
        char *key = strtok(line, ":");
        char *vals = strtok(NULL, ":");
        if (!key || !vals)
            continue;
        while (*vals == ' ') vals++;
        Entry *e = find_entry(dict, key);
        if (!e) {
            dict = add_entry(dict, key);
            e = dict;
        }
        char *tok = strtok(vals, " ");
        while (tok) {
            e->values = add_value(e->values, tok);
            tok = strtok(NULL, " ");
        }
    }
    printf("P1 : %llu\n", parcourir_dico(dict, "you","out"));
    unsigned long long nb2;
    unsigned long long a1 = parcourir_dico(dict,"svr","fft");
    unsigned long long b1 = parcourir_dico(dict,"fft","dac");
    unsigned long long c1 = parcourir_dico(dict,"dac","out");
    unsigned long long a2 = parcourir_dico(dict,"svr","dac");
    unsigned long long b2 = parcourir_dico(dict,"dac","fft");
    unsigned long long c2 = parcourir_dico(dict,"fft","out");
    nb2 = a1*b1*c1 + a2*b2*c2;
    printf("P2 : %llu\n", nb2);
    free_dict(dict);
}


int main(void) {
    FILE *fichier = fopen("entree/docday11.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}
