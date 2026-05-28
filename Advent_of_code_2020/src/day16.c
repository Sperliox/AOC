#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../lib/dynamique_tab.h"
#include "../../lib/dico.h"
#include "../../lib/ldc.h"

typedef struct{
    int min_1,min_2,max_1,max_2;
    char name[200];
}Data;

void find_field(DynamicArray* tab, DynamicArray* tab_ticket, Dict* dico) {
    long val;
    for(long long i = 0; i < dico->size; i++) {
        Data* d = (Data*)tab->data[i];
        struct ldc** l = (struct ldc**)get_value(dico, d->name);
        if(*l == NULL)
            continue;
        struct ldc* current = *l;
        int first = 1;
        while(current != NULL && (first || current != *l)) {
            first = 0;
            struct ldc* next = current->suiv;
            int index = *(int*)current->data;
            val = *(long*)tab_ticket->data[index];
            if(val == 0 ) {
                current = next;
                continue;
            }
            if(!(d->min_1 <= val && val <= d->max_1) && !(d->min_2 <= val && val <= d->max_2)) {
                ldc_supprime(l, current);
                current = *l;
                first = 1;
            }           
            else {
                current = next;
            }
        }
    }
}

void resolve_fields(Dict* dico) {
    int changed = 1;
    while(changed) {
        changed = 0;
        for(long long i = 0; i < dico->size; i++) {
            char* key = (char*) dico->keys->data[i];
            struct ldc** ll = (struct ldc**) get_value(dico, key);
            struct ldc* l = *ll;
            if(l != NULL && ldc_taille(l) == 1) {
                int val = *(int*) l->data;
                for(long long j = 0; j < dico->size; j++) {
                    if(i == j)
                        continue;
                    char* key2 = (char*) dico->keys->data[j];
                    struct ldc** ll2 = (struct ldc**) get_value(dico, key2);
                    struct ldc* l2 = *ll2;
                    if(l2 == NULL || ldc_taille(l2) == 1)
                        continue;
                    struct ldc* current = l2;
                    int first = 1;
                    while(current != NULL && (first || current != l2)) {
                        first = 0;
                        struct ldc* next = current->suiv;
                        if(*(int*) current->data == val) {
                            ldc_supprime(ll2, current);
                            changed = 1;
                            break;
                        }
                        current = next;
                    }
                }
            }
        }
    }
}

long long calculate_res2(Dict* dico, DynamicArray* tab) {
    char chaine[500];
    long long res = 1;
    for(long long i=0 ; i<dico->size;i++) {
        strcpy(chaine,(char*) dico->keys->data[i]);
        if (strncmp(chaine, "departure ", 10) == 0) {
            struct ldc** ll = (struct ldc**) get_value(dico, chaine);
            struct ldc* l = *ll;
            if(ldc_taille(l) != 1) {
                printf("Euhhh pb");
            }
            else {
                res*= *(long*) tab->data[*(int*) l->data];
            }
        }  
    }
    return res;
}

long traiter_ticket(DynamicArray* tab, DynamicArray* tab_ticket) {
    if(!tab || !tab->data || !tab_ticket || !tab_ticket->data ) {
        return -1;
    }
    int validate;
    for(unsigned long long i=0;i<tab_ticket->size; i++) {
        validate = 0;
        long val = *(long*) tab_ticket->data[i];
        for (unsigned long long j=0; j<tab->size; j++) {
            Data* d = (Data*) tab->data[j];
            if((d->min_1 <= val && val <= d->max_1) || (d->min_2 <= val && val <= d->max_2)) {
                validate = 1;
                break;
            }
        }
        if(!validate) {
            return val;
        }
    }
    return 0;
}

void lire_fichier(FILE* fichier) {
    long res1 = 0;
    long temp;
    long long res2 = 0;
    DynamicArray* tab = dynamic_array_create(100, TYPE_DEFAULT);
    DynamicArray* tab_ticket;
    DynamicArray* ticket_me = dynamic_array_create(10, TYPE_LONG);
    Dict* dico = create_dico(TYPE_STRING, TYPE_LDC);
    char ligne[500];
    char name[200];
    int me = 1;
    int min1, min2, max1, max2;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (sscanf(ligne, "%199[^:]: %d-%d or %d-%d", name, &min1, &max1, &min2, &max2) == 5) {
            Data* d = malloc(sizeof(Data));
            d->min_1 = min1;
            d->max_1 = max1;
            d->min_2 = min2;
            d->max_2 = max2;
            strcpy(d->name, name);
            dynamic_array_push(tab, d);
            struct ldc** liste = malloc(sizeof(struct ldc*));
            *liste = NULL;
            add_values(dico, strdup(name), liste);
            continue;
        }
        if (ligne[0] == '\n' || ligne[0] == '\0') {
            continue;
        }

        if (strchr(ligne, ':') != NULL) {
            continue;
        }
        if (me) {
            me = 0;
            char* token = strtok(ligne, ",");
            while (token != NULL) {
                long val = atoll(token);
                long* ptr_val = malloc(sizeof(long));
                *ptr_val = val;
                dynamic_array_push(ticket_me, ptr_val);
                token = strtok(NULL, ",");
            }
            for (unsigned long long i = 0; i < tab->size; i++) {
                Data* d = (Data*) tab->data[i];
                for(unsigned long long j=0; j< ticket_me->size; j++) {
                    int* ptr_val = malloc(sizeof(int));
                    *ptr_val = j;
                    ldc_insere_fin((struct ldc**) get_value(dico, d->name), ptr_val);
                }
            }
            continue;
        }
        char* token = strtok(ligne, ",");
        tab_ticket = dynamic_array_create(10, TYPE_LONG);
        while (token != NULL) {
            long val = atoll(token);
            long* ptr_val = malloc(sizeof(long));
            *ptr_val = val;
            dynamic_array_push(tab_ticket, ptr_val);
            token = strtok(NULL, ",");
        }
        temp = traiter_ticket(tab, tab_ticket);
        res1 += temp;
        if (temp == 0) {
            find_field(tab,tab_ticket,dico);
        }
        dynamic_array_destroy(tab_ticket);
    }
    resolve_fields(dico);
    res2 = calculate_res2(dico,ticket_me);
    printf("P1 : %ld\n", res1);
    printf("P2 : %lld\n", res2);
    dynamic_array_destroy(tab);
    dynamic_array_destroy(ticket_me);
    destruct_dico(dico);
}

int main(void) {
    FILE* fichier = fopen("entree/docday16.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}