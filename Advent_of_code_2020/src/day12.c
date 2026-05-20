#include <stdio.h>
#include "../../lib/dynamique_tab.h"
#include <stdlib.h>
#include <math.h>

typedef struct{
    char dir;
    int n;
}Data;

int deplacement2(DynamicArray* tab) {
    int x_ship = 0;
    int x_balise = 10;
    int y_balise = 1;
    int y_ship = 0;
    int temp;
    for (unsigned long long i = 0; i < tab->size; i++) {
        Data* d = tab->data[i];
        switch (d->dir) {
            case 'F':
                x_ship += x_balise * d->n;
                y_ship += y_balise * d->n;
                break;
            case 'R': {
                double radians = -d->n * M_PI / 180.0;
                double cos_theta = cos(radians);
                double sin_theta = sin(radians);
                temp = x_balise;
                x_balise = (int)round(x_balise * cos_theta - y_balise * sin_theta);
                y_balise = (int)round(temp * sin_theta + y_balise * cos_theta);
                break;

            }
            case 'L': {
                double radians = +d->n * M_PI / 180.0;
                double cos_theta = cos(radians);
                double sin_theta = sin(radians);
                temp = x_balise;
                x_balise = (int)round(x_balise * cos_theta - y_balise * sin_theta);
                y_balise = (int)round(temp * sin_theta + y_balise * cos_theta);
                break;
            }
            case 'W': x_balise -= d->n; break;
            case 'E': x_balise += d->n; break;
            case 'N': y_balise += d->n; break;
            case 'S': y_balise -= d->n; break;
            default: break;
        }
    }
    return abs(x_ship) + abs(y_ship);

}

int deplacement(DynamicArray* tab) {
    if (!tab || !tab->data) {
        return 0;
    }
    int mv_x = 1;
    int mv_y = 0;
    int x = 0;
    int y = 0;
    int temp;

    for (unsigned long long i = 0; i < tab->size; i++) {
        Data* d = tab->data[i];
        switch (d->dir) {
            case 'F':
                x += mv_x * d->n;
                y += mv_y * d->n;
                break;
            case 'R': {
                int rotations = ((int) d->n / 90) % 4;
                for (int j = 0; j < rotations; j++) {
                    temp = mv_x;
                    mv_x = mv_y;
                    mv_y = -temp;
                }
                break;
            }
            case 'L': {
                int rotations = ((int) d->n / 90) % 4;
                for (int j = 0; j < rotations; j++) {
                    temp = mv_x;
                    mv_x = -mv_y;
                    mv_y = temp;
                }
                break;
            }
            case 'W': x -= d->n; break;
            case 'E': x += d->n; break;
            case 'N': y += d->n; break;
            case 'S': y -= d->n; break;
            default: break;
        }
    }
    return abs(x) + abs(y);
}

void lire_fichier(FILE* fichier) {
    int res1 = 0;
    long long res2 = 0;
    DynamicArray* tab = dynamic_array_create(10,TYPE_DEFAULT);
    char ligne[50];
    int val =0;
    char d;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        sscanf(ligne,"%c%d",&d,&val);
        Data* data = malloc(sizeof(Data));
        data->dir = d;
        data->n = val;
        dynamic_array_push(tab, data);

    }
    res1 = deplacement(tab);
    res2 = deplacement2(tab);
    printf("P1 : %d\n",res1);
    printf("P2 : %lld\n",res2);
    dynamic_array_destroy(tab);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday12.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}