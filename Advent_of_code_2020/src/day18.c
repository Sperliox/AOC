#include <stdio.h>
#include "../../lib/queue.h"
#include <stdlib.h>


long long calculer_ligne2(Queue* q) {
    long long res = 1;
    long long current_sum = 0;
    char val;
    int para = 1;
    char op = '+';
    Queue* q_para;
    while(!queue_empty(q)) {
        queue_pop(q, &val);
        if(val == '(') {
            q_para = queue_create(100, sizeof(char));
            para = 1;   
            while(para > 0) {
                queue_pop(q, &val);
                if(val == '(') {
                    para++;
                    queue_push(q_para, &val);
                }
                else if(val == ')') {
                    para--;
                    if(para > 0) {
                        queue_push(q_para, &val);
                    }
                }
                else {
                    queue_push(q_para, &val);
                }
            }
            long long temp = calculer_ligne2(q_para);
            if(op == '+') current_sum += temp;
            else current_sum *= temp;
            continue;
        }
        if(val == '+') {
            op = '+';
            continue;
        }
        if(val == '*') {
            res *= current_sum;
            current_sum = 0;
            op = '+';
            continue;
        }

        if(val >= '0' && val <= '9') {
            long long temp = val - '0';
            if(op == '+') current_sum += temp;
            else current_sum *= temp;
        }
    }
    res *= current_sum;
    queue_free(q);
    return res;
}

long long calculer_ligne1(Queue* q) {
    long long res = 0;
    char val;
    int para = 1;
    char op = '+';
    Queue* q_para;
    while(!queue_empty(q)) {
        queue_pop(q,&val);
        if(val == '(') {
            q_para = queue_create(100,sizeof(char));
            para = 1;
            while(para > 0) {
                queue_pop(q,&val);
                if(val == '(') {
                    para++;
                    queue_push(q_para,&val);
                    continue;
                }
                if(val == ')') {
                    para--;
                    if(para) {
                        queue_push(q_para,&val);
                    }
                    continue;
                }
                queue_push(q_para,&val);
            }
            long long temp = calculer_ligne1(q_para);
            if(op == '+'){
                res+=temp;
            }
            else{
                res*=temp;
            }
            continue;
        }
        if(val == '+') {
            op = '+';
            continue;
        }
        if(val == '*') {
            op = '*';
            continue;
        }
        if(val >= '0' && val <= '9') {
            long long temp = val - '0';
            if(op == '+') {
                res+= temp;
            }
            else {
                res*= temp;
            }
        }
    }
    queue_free(q);
    return res;
}

void lire_fichier(FILE* fichier) {
    long long res1 = 0;
    long long res2 = 0;
    char ligne[200];
    Queue* queue;
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        queue = queue_create(100,sizeof(char));
        int i=0;
        while(ligne[i] != '\0') {
            if(ligne[i] != ' ') {
                queue_push(queue,&ligne[i]);
            }
            i++;
        }
        Queue* q = queue_copy(queue);
        res1 += calculer_ligne1(queue);
        res2 += calculer_ligne2(q);
    }   
    printf("P1 : %lld\n", res1);
    printf("P2 : %lld\n", res2);
}


int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday18.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}