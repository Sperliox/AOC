#include <stdio.h>
#include <stdlib.h>
#include "../../lib/dico.h"

void lire_fichier(FILE* fichier) {
    unsigned long long res1 = 0;
    unsigned long long res2 = 0;
    char ligne[500];
    Dict* dico = create_dico(TYPE_LONG_LONG,TYPE_LONG_LONG);
    long long ind = -1;
    long long val;
    long long val_modif;
    char mask[37] = {0};
    long long* mem = calloc(100000, sizeof(long long));
    while (fgets(ligne, sizeof(ligne), fichier)) {
        if (sscanf(ligne, "mask = %36s", mask) == 1)
            continue;
        if (sscanf(ligne, "mem[%lld] = %lld", &ind, &val) == 2) {
            val_modif = val;

            for (int i = 0; i < 36; i++) {
                long long bit = 1LL << (35 - i);
                if (mask[i] == '0') {
                    val_modif &= ~bit;
                }
                else if (mask[i] == '1') {
                    val_modif |= bit;
                }
            }
            if (ind >= 0 && ind < 100000)
                mem[ind] = val_modif;

            int x_positions[36];
            int x_count = 0;
            unsigned long long base = ind;
            for (int i = 0; i < 36; i++) {
                long long bit = 1LL << (35 - i);
                if (mask[i] == '1') {
                    base |= bit;
                }
                else if (mask[i] == 'X') {
                    x_positions[x_count++] = (35 - i);
                }
            }
            unsigned long long combinations = 1ULL << x_count;
            for (unsigned long long  c = 0; c < combinations; c++) {
                unsigned long long addr = base;
                for (int b = 0; b < x_count; b++) {
                    long long bit = 1LL << x_positions[b];
                    if (c & (1 << b)) {
                        addr |= bit;
                    } else {
                        addr &= ~bit;
                    }
                }
                long long* ptr_val = malloc(sizeof(long long));
                *ptr_val = val;
                long long* ptr_val2 = malloc(sizeof(long long));
                *ptr_val2 = addr;
                add_values(dico,ptr_val2,ptr_val);
            }
        }
    }
    for (int i = 0; i < 100000; i++)
        res1 += mem[i];
    for (int i = 0; i < dico->size; i++)
        res2 += *(long long*) dico->values->data[i];
    
    printf("P1 : %llu\n", res1);
    printf("P2 : %llu\n", res2);

    free(mem);
    destruct_dico(dico);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday14.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}