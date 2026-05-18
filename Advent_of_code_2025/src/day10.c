#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../../lib/queue.h"
#include <glpk.h>

typedef struct {
    int nLights;
    int* goal;
    int nButtons;
    int** buttons;
    int* buttonSizes;
    int* voltages;

} Puzzle;

typedef struct Node{
    int button;
    int prev;
}Node;

void freePuzzle(Puzzle *p) {
    for (int i = 0; i < p->nButtons; i++)
        free(p->buttons[i]);
    free(p->buttons);
    free(p->buttonSizes);
    free(p->goal);
    free(p->voltages);
}

Puzzle parse_line(const char* ligne) {
    Puzzle p = {0};
    char buffer[512];
    strcpy(buffer, ligne);

    // --- Lire goal entre [ ] ---
    char* start_goal = strchr(buffer, '[');
    char* end_goal = strchr(buffer, ']');
    if(!start_goal || !end_goal) { fprintf(stderr, "Format goal incorrect\n"); exit(1); }
    int nLights = end_goal - start_goal - 1;
    p.nLights = nLights;
    p.goal = malloc(nLights * sizeof(int));
    for(int i=0;i<nLights;i++)
        p.goal[i] = (start_goal[i+1] == '#') ? 1 : 0;

    // --- Lire voltages entre { } ---
    char* start_volt = strchr(buffer, '{');
    char* end_volt = strchr(buffer, '}');
    if(!start_volt || !end_volt) { fprintf(stderr, "Format voltages incorrect\n"); exit(1); }
    p.voltages = malloc(nLights * sizeof(int));
    char tmp[128];
    strncpy(tmp, start_volt+1, end_volt - start_volt - 1);
    tmp[end_volt - start_volt - 1] = '\0';
    int idx = 0;
    char* tok = strtok(tmp, ",");
    while(tok) {
        p.voltages[idx++] = atoi(tok);
        tok = strtok(NULL, ",");
    }

    // --- Lire boutons ( ) ---
    p.nButtons = 0;
    p.buttons = malloc(50 * sizeof(int*));
    p.buttonSizes = malloc(50 * sizeof(int));
    char* ptr = buffer;
    while((ptr = strchr(ptr, '('))) {
        ptr++;
        char* close = strchr(ptr, ')');
        char temp[128];
        strncpy(temp, ptr, close - ptr);
        temp[close - ptr] = '\0';

        // Créer vecteur bouton complet de taille nLights
        p.buttons[p.nButtons] = calloc(nLights, sizeof(int));
        p.buttonSizes[p.nButtons] = nLights;

        // Remplir les positions indiquées
        char* tok2 = strtok(temp, ",");
        while(tok2) {
            int pos = atoi(tok2);
            if(pos >=0 && pos < nLights) p.buttons[p.nButtons][pos] = 1;
            tok2 = strtok(NULL, ",");
        }

        p.nButtons++;
        ptr = close + 1;
    }

    return p;
}


int resolve_line1(Puzzle* p) {
    int nb_lights = p->nLights;
    int nb_buttons = p->nButtons;

    int target = 0;
    for(int i = 0; i < nb_lights; i++)
        if(p->goal[i])
            target |= (1 << i);

    int* mask = calloc(nb_buttons, sizeof(int));
    for(int i = 0; i < nb_buttons; i++){
        for(int j = 0; j < nb_lights; j++){
            if(p->buttons[i][j])
                mask[i] |= (1 << j);
        }
    }
    int maxState = 1 << nb_lights;
    int* visited = calloc(maxState, sizeof(int));
    Node* parent = malloc(sizeof(Node) * maxState);
    for(int i = 0; i < maxState; i++){
        parent[i].prev = -1;
        parent[i].button = -1;
    }

    Queue* q = queue_create(maxState, sizeof(int));
    int start = 0;
    queue_push(q, &start);
    visited[start] = 1;

    int state;
    while(!queue_empty(q)) {
        queue_pop(q, &state);

        if(state == target) {
            int len = 0;
            while(state != start) {
                state = parent[state].prev;
                len++;
            }
            free(mask); 
            free(visited); 
            free(parent);
            queue_free(q);
            return len;
        }
        for(int b = 0; b < nb_buttons; b++) {
            int next = state ^ mask[b]; 
            if(!visited[next]) {
                visited[next] = 1;
                parent[next].prev = state;
                parent[next].button = b;
                queue_push(q, &next);
            }
        }
    }
    return -1;
}

int resolve_line2(Puzzle* p) {
    for (int btn_idx = 0; btn_idx < p->nButtons; btn_idx++) {
        if (p->buttonSizes[btn_idx] < p->nLights) {
            int* new_btn = calloc(p->nLights, sizeof(int));
            for (int light_idx = 0; light_idx < p->buttonSizes[btn_idx]; light_idx++) {
                new_btn[light_idx] = p->buttons[btn_idx][light_idx];
            }
            free(p->buttons[btn_idx]);
            p->buttons[btn_idx] = new_btn;
            p->buttonSizes[btn_idx] = p->nLights;
        }
    }

    glp_prob* lp = glp_create_prob();
    glp_set_prob_name(lp, "button_problem");
    glp_set_obj_dir(lp, GLP_MIN);
    glp_term_out(GLP_OFF); 

    glp_add_cols(lp, p->nButtons);
    for (int btn_idx = 0; btn_idx < p->nButtons; btn_idx++) {
        glp_set_col_kind(lp, btn_idx + 1, GLP_IV);
        glp_set_col_bnds(lp, btn_idx + 1, GLP_LO, 0.0, 0.0);
        glp_set_obj_coef(lp, btn_idx + 1, 1.0);
    }
    glp_add_rows(lp, p->nLights);
    for (int light_idx = 0; light_idx < p->nLights; light_idx++) {
        glp_set_row_bnds(lp, light_idx + 1, GLP_FX, p->voltages[light_idx], p->voltages[light_idx]);
    }

    int max_non_null = p->nLights * p->nButtons;
    int* rows = malloc((max_non_null + 1) * sizeof(int));
    int* cols = malloc((max_non_null + 1) * sizeof(int));
    double* vals = malloc((max_non_null + 1) * sizeof(double));
    int pos = 1;
    for (int light_idx = 0; light_idx < p->nLights; light_idx++) {
        for (int btn_idx = 0; btn_idx < p->nButtons; btn_idx++) {
            rows[pos] = light_idx + 1;
            cols[pos] = btn_idx + 1;
            vals[pos] = p->buttons[btn_idx][light_idx];
            pos++;
        }
    }

    glp_load_matrix(lp, pos - 1, rows, cols, vals);
    glp_iocp params;
    glp_init_iocp(&params);
    params.presolve = GLP_ON;
    glp_intopt(lp, &params);
    int result = (int)glp_mip_obj_val(lp);
    free(rows);
    free(cols);
    free(vals);
    glp_delete_prob(lp);
    return result;
}





int traiter_fichier(FILE *fichier,int resolve_line(Puzzle*)) {
    int nb = 0;
    char ligne[300];
    int i =0;
    while (fgets(ligne, sizeof(ligne), fichier)) {
        Puzzle p = parse_line(ligne);
        int val=resolve_line(&p);
        if(val == -1){
            printf("pb : %d\n",i);
        }
        nb+=val;
        freePuzzle(&p);
        i++;
    }
    return nb;
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday10.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    int res1 = traiter_fichier(fichier, resolve_line1);
    rewind(fichier);
    int res2 = traiter_fichier(fichier, resolve_line2);
    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);
    fclose(fichier);
    return 0;
}