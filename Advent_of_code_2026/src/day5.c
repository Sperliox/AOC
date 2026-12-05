#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../lib/hash.h"

typedef struct {
    int nargs;
    union {
        int (*f1)(int);
        int (*f2)(int, int);
        int (*f3)(int, int, int);
    } fn;
    int a[2];
} Partial;

int call(const Partial* p, int x) {
    switch (p->nargs) {
        case 1:  return p->fn.f1(x);
        case 2:  return p->fn.f2(x, p->a[0]);
        case 3:  return p->fn.f3(x, p->a[0], p->a[1]);
    }
    return 0;
}

int decimalToOctal(int n){
    if (n == 0){
        return 0;
    }
    int octal[sizeof(n) * 8];
    int i = 0;
    while (n > 0){
        octal[i] = n % 8;
        n /= 8;
        i++;
    }
    int res = 0;
    for (int j = i - 1; j >= 0; j--) {
        res = 10*res + octal[j];
    }
    return res;
}

int bksp(int n) {
    if(n<10) {
        return 0;
    }
    return n/10;
}

int add_end(int n, int new_digit) {
    if(n == 0) {
        return new_digit;
    }
    return 10*n+new_digit;
}

int mul(int n, int m) {
    return n*m;
}

int divide(int n, int p) {
    return n/p;
}

int replace_digit(int n, int old, int new){
    int result = 0, multiply = 1;
    while (n / 10 > 0) {
        int remainder = n % 10;
        if (remainder == old)
            result = result + new * multiply;
        else 
            result = result + remainder * multiply;
        multiply *= 10;
        n = n / 10; 
    }
    if (n == old)
        result = result + new * multiply;
    else
        result = result + n * multiply;
    return result;
}

long long sum_value(HashTable* res) {
    long long sum = 0;
    for(int i=0; i<res->size; i++) {
        Elt* item = res->items[i];
            if(item == NULL) {
                continue;
            }
            long long val = *(long long*) item->key;
            sum+=val;
    }
    return sum;
}

int nb_chiffres(long long n) {
    int d = 1;
    while (n >= 10) {
        n /= 10;
        d++;
    }
    return d;
}


int calculate(Partial* tab, int len, int max_op) {
    HashTable* res = ht_new(TYPE_LONG_LONG , TYPE_LONG);
    HashTable* curr = ht_new(TYPE_LONG_LONG , TYPE_LONG);
    HashTable* suiv;
    long long z = 0;
    ht_insert(curr, &z, &z);
    ht_insert(res, &z, &z);
    for(int i=0; i<max_op; i++) {
        suiv = ht_new(TYPE_LONG_LONG , TYPE_LONG);
        for(int j=0; j<curr->size; j++) {
            Elt* item = curr->items[j];
            if(item == NULL) {
                continue;
            }
            long long val = *(long long*) item->key;
            for(int k=0; k<len; k++) {
                long long new_val = call(&tab[k],val);
                ht_insert(suiv, &new_val, &z);
                ht_insert(res, &new_val, &z);
                
            }
        }
        ht_del_hash_table(curr);
        curr = suiv;
    }
    int nb = sum_value(res);
    ht_del_hash_table(res);
    ht_del_hash_table(curr);
    return nb;
    
}

int calculate2(Partial* tab, int len, int max_digit) {
    HashTable* res = ht_new(TYPE_LONG_LONG, TYPE_LONG);
    HashTable* curr = ht_new(TYPE_LONG_LONG, TYPE_LONG);
    HashTable* suiv;
    long long z = 0;
    ht_insert(curr, &z, &z);
    ht_insert(res, &z, &z);
    while (curr->count > 0) {
        suiv = ht_new(TYPE_LONG_LONG, TYPE_LONG);
        for (int j = 0; j < curr->size; j++) {
            Elt* item = curr->items[j];
            if (item == NULL) {
                continue;
            }
            long long val = *(long long*) item->key;
            for (int k = 0; k < len; k++) {
                long long new_val = call(&tab[k], val);
                if (nb_chiffres(new_val) > max_digit) {
                    continue;
                }
                int avant = res->count;
                ht_insert(res, &new_val, &z);
                if (res->count > avant) {
                    ht_insert(suiv, &new_val, &z);
                }
            }
        }
        ht_del_hash_table(curr);
        curr = suiv;
    }

    int nb = sum_value(res);
    ht_del_hash_table(res);
    ht_del_hash_table(curr);
    return nb;
}

int lire_ops(FILE* fichier, Partial* tab) {
    char ligne[1024];
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        return -1;
    }
    int n = 0;
    const char* p = ligne;
    while ((p = strchr(p, '[')) != NULL) {
        const char* q = strchr(p, ']');
        if (q == NULL || n >= 20) {
            return -1;
        }
        char tok[32];
        int len = (int)(q - p - 1);
        if (len <= 0 || len >= (int)sizeof(tok)) {
            return -1;
        }
        memcpy(tok, p + 1, len);
        tok[len] = '\0';
        long long a, b;
        Partial* t = &tab[n];
        memset(t, 0, sizeof(*t));
        if (strcmp(tok, "oct") == 0) {
            t->nargs = 1;
            t->fn.f1 = decimalToOctal;
        } else if (strcmp(tok, "bksp") == 0) {
            t->nargs = 1;
            t->fn.f1 = bksp;
        } else if (sscanf(tok, "%lld->%lld", &a, &b) == 2) {
            t->nargs = 3;
            t->fn.f3 = replace_digit;
            t->a[0] = a;
            t->a[1] = b;
        } else if (tok[0] == '*' && sscanf(tok + 1, "%lld", &a) == 1) {
            t->nargs = 2;
            t->fn.f2 = mul;
            t->a[0] = a;
        } else if (tok[0] == '/' && sscanf(tok + 1, "%lld", &a) == 1) {
            t->nargs = 2;
            t->fn.f2 = divide;
            t->a[0] = a;
        } else if (sscanf(tok, "%lld", &a) == 1) {
            t->nargs = 2;
            t->fn.f2 = add_end;
            t->a[0] = a;
        } else {
            fprintf(stderr, "Token inconnu : [%s]\n", tok);
            return -1;
        }
        n++;
        p = q + 1;
    }
    return n;
    
}

void traiter_fichier(FILE* fichier) {
    Partial* tab = malloc(20*sizeof(Partial));
    int res1,res2;
    int len = lire_ops(fichier, tab);
    res1 = calculate(tab, len, 3);
    res2 = calculate2(tab, len, 4);
    printf("P1 : %d\n",res1);
    printf("P2 : %d\n",res2);
    free(tab);
}



int main(void) {
    FILE* fichier;
    fichier = fopen("entree/docday5.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    traiter_fichier(fichier);
    fclose(fichier);
    return 0;
}