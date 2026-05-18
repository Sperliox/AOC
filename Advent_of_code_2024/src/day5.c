#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


//5184


typedef struct {
    int nombre;            
    int tableau[100];
    int taille;   
} Donnee;

bool recherche(int n, Donnee tab) {
    for (int i = 0; i < tab.taille; i++) {
        if (tab.tableau[i] == n) {
            return true;
        }
    }
    return false;
}


bool test_coorect(Donnee* lst_nb,int* nombres,int count){
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (nombres[i] < 1 || nombres[i] > 100 || nombres[j] < 1 || nombres[j] > 100 ||
                        !(recherche(nombres[j], lst_nb[nombres[i]]))) {
                            return false;
                        }
        }
    }
    return true;
}

void reordonner(int *nombres, int count, Donnee *lst_nb) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (!recherche(nombres[j], lst_nb[nombres[i]])) {
                int temp = nombres[i];
                nombres[i] = nombres[j];
                nombres[j] = temp;
            }
        }
    }
}



// Traite le fichier ligne par ligne
void traiter_fichier(FILE* fichier) {
    int nb_corr = 0;
    int nb_false = 0;
    int n1, n2;
    int nombres[50];
    Donnee lst_nb[100];
    
    // Initialisation de lst_nb
    for (int i = 0; i < 100; i++) {
        lst_nb[i].nombre = i + 1;
        lst_nb[i].taille = 0;
    }

    char ligne[200];
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\n")] = '\0';  // Nettoie le caractère de fin de ligne

        // Analyse d'une ligne au format "n1|n2"
        if (sscanf(ligne, "%d|%d", &n1, &n2) == 2) {
            lst_nb[n1].tableau[lst_nb[n1].taille] = n2;
            lst_nb[n1].taille++;
        } else {
            // Analyse d'une ligne avec des nombres séparés par des virgules
            int count = 0;
            char *token = strtok(ligne, ",");
            while (token != NULL) {
                nombres[count++] = atoi(token);
                token = strtok(NULL, ",");
            }
            if (test_coorect(lst_nb,nombres,count)){
                nb_corr=nb_corr+nombres[count/2];
            }
            else{
                reordonner(nombres, count, lst_nb);
                nb_false=nb_false+nombres[count/2];
            }
        }
    }
    printf("%d  %d\n",nb_corr,nb_false);
}

int main(void) {
    FILE *fichier = fopen("entree/docday5.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}
