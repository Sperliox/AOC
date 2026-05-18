#include "dico.h"
#include "dynamique_tab.h"
#include "type.h"
#include <stdio.h>
#include <stdlib.h>

Dict* create_dico(TypeDonnee type_keys, TypeDonnee type_values){
    Dict* dico = malloc(sizeof(Dict));
    if(!dico) {
        return NULL;
    }
    dico->keys = dynamic_array_create(10, type_keys);
    dico->values = dynamic_array_create(10, type_values);
    if(!dico->keys || !dico->values) {
        free(dico);
        return NULL;
    }
    dico->size = 0;
    dico->type_keys = type_keys;
    dico->type_values = type_values;
    return dico;
}

void destruct_dico(Dict* dico){
    dynamic_array_destroy(dico->keys);
    dynamic_array_destroy(dico->values);
    free(dico);
}

void add_values(Dict* dico, void* key, void* value) {
    if (!dico || !key || !dico->keys || !dico->values)
        return;
    for (int i = 0; i < dico->size; i++) {
        if (equals(dico->type_keys, key, dico->keys->data[i])) {
            dico->values->data[i] = value;
            return;
        }
    }
    char *copy = strdup((char*)key);
    dynamic_array_push(dico->keys, copy);
    dynamic_array_push(dico->values, value);
    dico->size++;
}

void* get_value(Dict* dico, void* key){
    if(!dico || !dico->keys || !dico->values){
        return NULL;
    }
    for(int i=0; i<dico->size; i++) {
        if(equals(dico->type_keys, key, dico->keys->data[i])){
            return dico->values->data[i];
        }
    }
    return NULL;
} 

void* get_key(Dict* dico, void* value){
    if(!dico || !dico->keys || !dico->values){
        return NULL;
    }
    for(int i=0; i<dico->size; i++) {
        if(equals(dico->type_values, value, dico->values->data[i])){
            return dico->keys->data[i];
        }
    }
    return NULL;
} 
void affiche_dico(Dict* dico) {
    for(int i=0; i<dico->size; i++) {
        affiche(dico->keys->data[i], dico->type_keys);
        printf(" -> ");
        affiche(dico->values->data[i], dico->type_values);
        printf("\n");
    }
}