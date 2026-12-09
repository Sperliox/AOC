#ifndef DYNAMIQUE_TAB_H
#define DYNAMIQUE_TAB_H

#include <stddef.h>
#include "type.h"

typedef struct {
    void** data;
    unsigned long long size;
    unsigned long long capacity;
    TypeDonnee type;
} DynamicArray;

//Cree un tableau dynamique de capacité capacity
DynamicArray* dynamic_array_create(unsigned long long capacity, TypeDonnee type);

//Libere le tableau dynamique
void dynamic_array_destroy(DynamicArray* array);

//Ajoute un eleement a la fin du tableau
void dynamic_array_push(DynamicArray* array, void* element);

//Affiche le tableau et type c'est pour les ldc
void dynamic_array_print(DynamicArray* array, TypeDonnee type);

//Tri le tableau
void dynamic_array_sort(DynamicArray* array);

//Renvoie la valeur maximal du tableau
void* dynamic_array_max(DynamicArray* array);

//Insert un element a la position souhaité
void dynamic_array_insert(DynamicArray* array, unsigned long long pos, void* element);

void* dynamic_array_pop(DynamicArray* array);

#endif