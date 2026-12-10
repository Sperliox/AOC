#include "hash.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>

static size_t ht_data_size(TypeDonnee type) {
    switch (type) {
        case TYPE_INT:       return sizeof(int);
        case TYPE_DOUBLE:    return sizeof(double);
        case TYPE_LONG:      return sizeof(long);
        case TYPE_LONG_LONG: return sizeof(long long);
        case TYPE_STRING:    return 0;
        default:             return 0;
    }
}

static void* ht_copy_data(void* data, TypeDonnee type, size_t size) {
    if (data == NULL) return NULL;
    if (type == TYPE_STRING) return strdup(data);
    if (type == TYPE_DEFAULT) {
        void* copy = malloc(size);
        if (copy == NULL) return NULL;
        memcpy(copy, data, size);
        return copy;
    }
    size = ht_data_size(type);
    if (size == 0) return NULL;
    void* copy = malloc(size);
    if (copy == NULL) return NULL;
    memcpy(copy, data, size);
    return copy;
}


static uint64_t ht_hash(void* key, TypeDonnee type, size_t size) {
    uint64_t hash = 14695981039346656037ULL;
    const unsigned char* bytes;
    if (type == TYPE_DEFAULT) {
        bytes = key;
        for (size_t i = 0; i < size; i++) {
            hash ^= bytes[i];
            hash *= 1099511628211ULL;
        }
        return hash;
    }   
    if (type == TYPE_STRING) {
        bytes = key;
        while (*bytes) {
            hash ^= *bytes++;
            hash *= 1099511628211ULL;
        }
        return hash;
    }
    size = ht_data_size(type);
    double d;
    if (type == TYPE_DOUBLE) {
        d = *(const double*)key;
        if (d == 0.0) d = 0.0;   /* normalise -0.0 en +0.0 */
        bytes = (const unsigned char*)&d;
    } else {
        bytes = key;
    }
    for (size_t i = 0; i < size; i++) {
        hash ^= bytes[i];
        hash *= 1099511628211ULL;
    }
    return hash;
}

int ht_key_equals(HashTable* ht, void* a, void* b) {
    if (ht->type_key == TYPE_DEFAULT)
        return memcmp(a, b, ht->key_size) == 0;
    return equals(ht->type_key, a, b);
}

Elt* ht_new_item(HashTable* ht, void* key, void* value) {
    Elt* item = malloc(sizeof(Elt));
    if (item == NULL) return NULL;
    item->key = ht_copy_data(key, ht->type_key, ht->key_size);
    item->value = ht_copy_data(value, ht->type_value, 0);
    item->deleted = 0;
    if (item->key == NULL || item->value == NULL) {
        free(item->key);
        free(item->value);
        free(item);
        return NULL;
    }
    return item;
}

void ht_del_item(Elt* item) {
    if (item == NULL) return;
    free(item->key);
    free(item->value);
    free(item);
}

static int ht_insert_raw(HashTable* ht, Elt* item) {
    uint64_t hash = ht_hash(item->key, ht->type_key, ht->key_size);
    int index = (int)(hash % (uint64_t)ht->size);
    for (int i = 0; i < ht->size; i++) {
        int pos = (index + i) % ht->size;
        if (ht->items[pos] == NULL || ht->items[pos]->deleted) {
            if (ht->items[pos] != NULL)
                ht_del_item(ht->items[pos]);
            ht->items[pos] = item;
            ht->count++;
            return 1;
        }
    }
    return 0;
}

static int ht_resize(HashTable* ht) {
    int old_size = ht->size;
    Elt** old_items = ht->items;
    int new_size = old_size * 2 + 1;
    Elt** new_items = calloc((size_t)new_size, sizeof(Elt*));
    if (new_items == NULL) return 0;
    ht->items = new_items;
    ht->size = new_size;
    ht->count = 0;
    for (int i = 0; i < old_size; i++) {
        Elt* item = old_items[i];
        if (item != NULL && !item->deleted) {
            if (!ht_insert_raw(ht, item)) {
                free(new_items);
                ht->items = old_items;
                ht->size = old_size;
                ht->count = 0;
                for (int j = 0; j < old_size; j++) {
                    if (old_items[j] != NULL && !old_items[j]->deleted)
                        ht->count++;
                }
                return 0;
            }
        }
    }
    for (int i = 0; i < old_size; i++) {
        if (old_items[i] != NULL && old_items[i]->deleted)
            ht_del_item(old_items[i]);
    }
    free(old_items);
    return 1;
}

HashTable* ht_new(TypeDonnee type_key, TypeDonnee type_value, size_t key_size) {
    HashTable* ht = malloc(sizeof(HashTable));
    if (ht == NULL) return NULL;
    ht->size = 10;
    ht->count = 0;
    ht->type_key = type_key;
    ht->type_value = type_value;
    ht->key_size = key_size;
    ht->items = calloc((size_t)ht->size, sizeof(Elt*));
    if (ht->items == NULL) {
        free(ht);
        return NULL;
    }

    return ht;
}

int ht_find_index(HashTable* ht, void* key) {
    uint64_t hash = ht_hash(key, ht->type_key, ht->key_size);
    int index = (int)(hash % (uint64_t)ht->size);
    for (int i = 0; i < ht->size; i++) {
        int pos = (index + i) % ht->size;
        Elt* item = ht->items[pos];
        if (item == NULL) return -1;
        if (!item->deleted && ht_key_equals(ht, item->key, key))
            return pos;
    }

    return -1;
}

int ht_insert(HashTable* ht, void* key, void* value) {
    if (ht == NULL || key == NULL || value == NULL)
        return 0;
    int existing = ht_find_index(ht, key);
    if (existing != -1) {
        void* new_value = ht_copy_data(value, ht->type_value, 0);
        if (new_value == NULL) return 0;
        free(ht->items[existing]->value);
        ht->items[existing]->value = new_value;
        return 1;
    }
    if ((ht->count + 1) * 10 >= ht->size * 9) {
        if (!ht_resize(ht)) return 0;
    }
    Elt* item = ht_new_item(ht, key, value);
    if (item == NULL) return 0;

    if (!ht_insert_raw(ht, item)) {
        ht_del_item(item);
        return 0;
    }

    return 1;
}

void* ht_search(HashTable* ht, void* key) {
    if (ht == NULL || key == NULL) return NULL;

    int index = ht_find_index(ht, key);
    if (index == -1) return NULL;

    return ht->items[index]->value;
}

int ht_delete(HashTable* ht, void* key) {
    if (ht == NULL || key == NULL) return 0;

    int index = ht_find_index(ht, key);
    if (index == -1) return 0;

    Elt* item = ht->items[index];

    free(item->key);
    free(item->value);
    item->key = NULL;
    item->value = NULL;
    item->deleted = 1;

    ht->count--;
    return 1;
}

void ht_del_hash_table(HashTable* ht) {
    if (ht == NULL) return;
    for (int i = 0; i < ht->size; i++)
        ht_del_item(ht->items[i]);
    free(ht->items);
    free(ht);
}
