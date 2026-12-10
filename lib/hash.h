#ifndef HASH_H
#define HASH_H

#include "type.h"
#include <stddef.h>

typedef struct {
    void* key;
    void* value;
    int deleted;
} Elt;

typedef struct {
    int size;
    size_t key_size;
    int count;
    Elt** items;
    TypeDonnee type_key;
    TypeDonnee type_value;
} HashTable;

//Creer un nouvelle ht 
HashTable* ht_new(TypeDonnee type_key, TypeDonnee type_value, size_t key_size);

//Ajout un element dans la ht
int ht_insert(HashTable* ht, void* key, void* value);

//Cherche un element dans la ht
void* ht_search(HashTable* ht, void* key);

//Retire l'element correspondant a la clé dans la ht
int ht_delete(HashTable* ht, void* key);

//Libere la mémoire de la ht
void ht_del_hash_table(HashTable* ht);

#endif
