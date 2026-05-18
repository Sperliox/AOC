#ifndef DICO_H
#define DICO_H

#include "dynamique_tab.h"
#include "type.h"

typedef struct{
    DynamicArray* keys;
    DynamicArray* values;
    long long int size;
    TypeDonnee type_keys;
    TypeDonnee type_values;
}Dict;


//Creation d'un dictionnaire
Dict* create_dico(TypeDonnee type_keys, TypeDonnee type_values);

//Liberation de la mémoire assoicié au dictionaire
void destruct_dico(Dict* dico);

/*Ajouter le couple (key, value) dans le dico
Si key est déja dans le dico remplace la valeur associé par value
*/
void add_values(Dict* dico, void* key, void* value);

//Affiche le dicctionaire
void affiche_dico(Dict* dico);

//Récupere la valeur associé a la Clé
void* get_value(Dict* dico, void* key);

//Récupere une clé associé a la valeur
void* get_key(Dict* dico, void* value);

#endif