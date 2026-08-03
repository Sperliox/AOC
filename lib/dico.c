#include "dico.h"
#include "dynamique_tab.h"
#include "type.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ldc.h"

static long long binary_search(Dict* dico, void* key, int* found) {
    long long left = 0;
    long long right = dico->size - 1;
    while (left <= right) {
        long long mid = left + (right - left) / 2;
        int cmp = compare(dico->type_keys, key, dico->keys->data[mid]);
        if (cmp == 0) {
            *found = 1;
            return mid;
        }
        if (cmp < 0)
            right = mid - 1;
        else
            left = mid + 1;
    }

    *found = 0;
    return left;
}

Dict* create_dico(TypeDonnee type_keys, TypeDonnee type_values) {
    Dict* dico = malloc(sizeof(Dict));
    if (!dico)
        return NULL;
    dico->keys = dynamic_array_create(10, type_keys);
    dico->values = dynamic_array_create(10, type_values);
    if (!dico->keys || !dico->values) {
        free(dico);
        return NULL;
    }
    dico->size = 0;
    dico->type_keys = type_keys;
    dico->type_values = type_values;
    return dico;
}

void destruct_dico(Dict* dico) {
    if (!dico)
        return;
    dynamic_array_destroy(dico->keys);
    dynamic_array_destroy(dico->values);
    free(dico);
}


void add_values(Dict* dico, void* key, void* value) {
    if (!dico || !key) {
        return;
    }
    int found;
    long long pos = binary_search(dico, key, &found);
    void** values = dico->values->data;
    if (found) {
        free(values[pos]);
        values[pos] = value;
        free(key);
        return;
    }
    void* key_copy = NULL;
    switch (dico->type_keys) {
        case TYPE_LONG_LONG:
            key_copy = malloc(sizeof(long long));
            *(long long*)key_copy = *(long long*)key;
            break;
        case TYPE_LONG:
            key_copy = malloc(sizeof(long));
            *(long*)key_copy = *(long*)key;
            break;
        case TYPE_INT:
            key_copy = malloc(sizeof(int));
            *(int*)key_copy = *(int*)key;
            break;
        case TYPE_STRING:
            key_copy = strdup((char*)key);
            break;
        default:
            free(key);
            return;
    }
    dynamic_array_insert(dico->keys, pos, key_copy);
    dynamic_array_insert(dico->values, pos, value);
    dico->size++;
    free(key);
}


void* get_value(Dict* dico, void* key) {
    if (!dico || !key)
        return NULL;
    int found;
    long long pos = binary_search(dico, key, &found);
    if (!found)
        return NULL;
    return dico->values->data[pos];
}

void* get_key(Dict* dico, void* value) {
    if (!dico || !value)
        return NULL;
    void** keys = dico->keys->data;
    void** values = dico->values->data;
    for (long long i = 0; i < dico->size; i++) {
        if (equals(dico->type_values, value, values[i]))
            return keys[i];
    }
    return NULL;
}

void affiche_dico(Dict* dico) {
    for(int i=0; i<dico->size; i++) {
        affiche(dico->keys->data[i], dico->type_keys);
        if(dico->type_values == TYPE_LDC){ 
            printf(" : ");
            ldc_affiche(*(struct ldc**) dico->values->data[i],TYPE_LONG_LONG);
        }        
        else {
            printf(" -> ");
            affiche(dico->values->data[i], dico->type_values);
        }
        printf("\n");
    }
}