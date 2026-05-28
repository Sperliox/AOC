#include "type.h"
#include <stdio.h>
#include <math.h>



#define EPSILON 1e-9

static void affiche_int(void* data) {
    if (data != NULL) {
        printf("%d", *(int*)data);
    } else {
        printf("NULL");
    }
}

static void affiche_string(void* data) {
    if (data != NULL) {
        printf("%s", (char*)data);
    } else {
        printf("NULL");
    }
}

static void affiche_double(void* data) {
    if (data != NULL) {
        printf("%f", *(double*)data);
    } else {
        printf("NULL");
    }
}

static void affiche_adresse(void* data) {
    printf("%p", data);
}


static void affiche_long(void* data) {
    if (data != NULL) {
        printf("%ld", *(long*)data);
    } else {
        printf("NULL");
    }
}

static void affiche_long_long(void* data) {
    if (data != NULL) {
        printf("%lld", *(long long*)data);
    } else {
        printf("NULL");
    }
}


void affiche(void* data, int type) {

    switch (type) {
        case TYPE_INT:
            affiche_int(data);
            break;
        case TYPE_STRING:
            affiche_string(data);
            break;
        case TYPE_DOUBLE:
            affiche_double(data);
            break;
        case TYPE_LONG:
            affiche_long(data);
            break;
        case TYPE_LONG_LONG:
            affiche_long_long(data);
            break;
        default:
            affiche_adresse(data);
            break;
    }
}

int compare(int type, void* a, void* b) {
    switch (type) {
        case TYPE_INT:
            return (*(int*)a > *(int*)b)
                 - (*(int*)a < *(int*)b);
        case TYPE_STRING:
            return strcmp((char*)a, (char*)b);
        case TYPE_DOUBLE: {
            double diff = *(double*)a - *(double*)b;
            if (fabs(diff) < EPSILON)
                return 0;
            return diff > 0 ? 1 : -1;
        }
        case TYPE_LONG:
            return (*(long*)a > *(long*)b)
                 - (*(long*)a < *(long*)b);
        case TYPE_LONG_LONG:
            return (*(long long*)a > *(long long*)b)
                 - (*(long long*)a < *(long long*)b);
        default:
            return 0;
    }
}

int equals(int type, void* a, void* b) {
    switch (type) {
        case TYPE_INT:
            return (*(int*)a == *(int*)b) ? 1 : 0;
        case TYPE_STRING:
            return strcmp((char*)a, (char*)b) == 0;
        case TYPE_DOUBLE: {
            double diff = *(double*)a - *(double*)b;
            return (fabs(diff) < EPSILON) ? 1 : 0;
        }
        case TYPE_LONG:
            return (*(long*)a == *(long*)b) ? 1 : 0;
        case TYPE_LONG_LONG:
            return (*(long long*)a == *(long long*)b) ? 1 : 0;
        default:
            return a == b;
    }
}