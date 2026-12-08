#ifndef _LDC_H_
#define _LDC_H_

#include <stdint.h>
#include "type.h"

struct ldc {
    void* data;
    struct ldc* suiv;
    struct ldc* prev;
};

typedef struct ldc ldc ;

// Insère la valeur data en fin de la liste pointée par pl
extern void ldc_insere_fin(ldc** pl, void *data);

// Affiche le contenu de la liste l
extern void ldc_affiche(ldc* l, int type);

// Retourne le nombre d'éléments contenus dans liste l
extern uint32_t ldc_taille(ldc* l);

// Retourne l'élément placé n positions après e
// préconditions:
//   - e non NULL
//   - il y a au moins n éléments après e
extern ldc* ldc_recupere_nieme(ldc* e, uint32_t n);

// Supprime l'élément e de la liste pointée par pl
// et libère la mémoire associée à e.
// préconditions:
//   - *pl non vide
//   - e non NULL
//   - e dans *pl
extern void ldc_supprime(ldc** pl, ldc* e);

// Libère la mémoire occupée par chacun des éléments
// de la liste l.
extern void ldc_libere(ldc* l);


#endif
