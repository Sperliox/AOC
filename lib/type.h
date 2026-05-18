#ifndef TYPE_H
#define TYPE_H

#include <string.h>

typedef enum {
    TYPE_INT,
    TYPE_STRING,
    TYPE_DOUBLE,
    TYPE_LONG,
    TYPE_LONG_LONG,
    TYPE_LDC,
    TYPE_DEFAULT
} TypeDonnee;

//Affiche la donne passé en parametre en fct de son type
void affiche(void* data, int type);

//Compare a et b (0 si a>=b ; 1 sinon)
int compare(int type, void* a, void* b);

//Renvoie 1 si a==b et 0 sinon 
int equals(int type, void* a, void* b);

#endif