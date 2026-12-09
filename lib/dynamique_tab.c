#include "dynamique_tab.h"
#include "ldc.h"
#include "type.h"
#include <stdlib.h>
#include <stdio.h>

DynamicArray* dynamic_array_create(unsigned long long initial_capacity, TypeDonnee type) {
    DynamicArray *array = malloc(sizeof(DynamicArray));
    if (!array) {
        return NULL;
    }
    if(type == TYPE_LDC) {
        array->data = calloc(initial_capacity,sizeof(struct ldc*));
    }
    else {
        array->data = calloc(initial_capacity, sizeof(void *));
    }
    if (!array->data) {
        free(array);
        return NULL;
    }
    array->type = type;
    array->size = 0;
    array->capacity = initial_capacity;
    return array;
}

void dynamic_array_destroy(DynamicArray* array) {
    if (!array) return;
    if (array->data) {
        for (unsigned long long i = 0; i < array->size; i++) {
            if (array->data[i] == NULL) continue;
            if (array->type == TYPE_LDC) {
                struct ldc** pl = (struct ldc**)array->data[i];
                ldc_libere(*pl); 
                free(pl);
            }
            else {
                free(array->data[i]);
            }
        }
        free(array->data);
    }
    free(array);
}

void dynamic_array_push(DynamicArray* array, void* element) {
    if (!array || !array->data) {
        return;
    }
    if(!element && array->type != TYPE_LDC){
        return;
    }
    if (array->size >= array->capacity) {
        unsigned long long new_capacity = array->capacity == 0 ? 1 : array->capacity * 2;
        void** new_data = (void**)realloc(array->data, new_capacity * sizeof(void *));
        if (!new_data) {
            return;
        }
        for (unsigned long long i = array->capacity; i < new_capacity; i++) {
            new_data[i] = NULL;
        }
        array->data = new_data;
        array->capacity = new_capacity;
    }

    array->data[array->size] = element;
    array->size++;
}

void dynamic_array_print(DynamicArray* array, TypeDonnee type) {
    if (!array) {
        printf("Tableau NULL.\n");
        return;
    }
    if(array->type != TYPE_LDC) {
        type = array->type;
    }
    printf("Tableau dynamique (taille: %llu, capacité: %llu) : [", array->size, array->capacity);
    for (size_t i = 0; i < array->size; i++) {
        if (array->type == TYPE_LDC) {
            ldc_affiche(*(struct ldc**) array->data[i],type);
        }
        affiche(array->data[i], array->type);
        if (i < array->size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}


static void swap(void** a, void** b) {
    void* temp = *a;
    *a = *b;
    *b = temp;
}

static int partition(void** data, int low, int high, TypeDonnee type) {
    void* pivot = data[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (compare(type, data[j], pivot) < 0) {
            i++;
            swap(&data[i], &data[j]);
        }
    }
    swap(&data[i + 1], &data[high]);
    return i + 1;
}

static void quicksort(void** data, int low, int high, TypeDonnee type) {
    if (low < high) {
        int pi = partition(data, low, high, type);
        quicksort(data, low, pi - 1, type);
        quicksort(data, pi + 1, high, type);
    }
}

void dynamic_array_sort(DynamicArray* array) {
    if (array == NULL || array->data == NULL || array->size == 0) {
        return;
    }
    quicksort(array->data, 0, array->size - 1,array->type);
}

void* dynamic_array_max(DynamicArray* array){
    if (!array || !array->data || array->size == 0)
        return NULL;
    void* max = array->data[0];
    for (unsigned long long i = 1; i < array->size; i++) {
        if (compare(array->type, max, array->data[i]) < 0) {
            max = array->data[i];
        }
    }
    return max;
}

void dynamic_array_insert(DynamicArray* array, unsigned long long pos, void* element) {
    if (!array || pos > array->size)
        return;
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->data = realloc(array->data, array->capacity * sizeof(void*));
    }
    for (long long i = array->size; i > (long long)pos; i--) {
        array->data[i] = array->data[i - 1];
    }
    array->data[pos] = element;
    array->size++;
}

void* dynamic_array_pop(DynamicArray* array) {
    if (!array || !array->data || array->size == 0) {
        return NULL;
    }
    array->size--;
    void* element = array->data[array->size];
    array->data[array->size] = NULL;
    return element;
}