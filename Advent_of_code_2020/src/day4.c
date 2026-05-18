#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char byr[8];
    char iyr[8];
    char eyr[8];
    char hgt[16];
    char hcl[16];
    char ecl[8];
    char pid[16];
    char cid[16];
} Passport;

void reset_passport(Passport *p){
    memset(p, 0, sizeof(Passport));
}

void set_field(Passport *p, char *key, char *value) {
    if (strcmp(key, "byr") == 0)
        strcpy(p->byr, value);
    else if (strcmp(key, "iyr") == 0)
        strcpy(p->iyr, value);
    else if (strcmp(key, "eyr") == 0)
        strcpy(p->eyr, value);
    else if (strcmp(key, "hgt") == 0)
        strcpy(p->hgt, value);
    else if (strcmp(key, "hcl") == 0)
        strcpy(p->hcl, value);
    else if (strcmp(key, "ecl") == 0)
        strcpy(p->ecl, value);
    else if (strcmp(key, "pid") == 0)
        strcpy(p->pid, value);
    else if (strcmp(key, "cid") == 0)
        strcpy(p->cid, value);
}

int check_passport(Passport* p) {
    return
        p->byr[0] != '\0' &&
        p->iyr[0] != '\0' &&
        p->eyr[0] != '\0' &&
        p->hgt[0] != '\0' &&
        p->hcl[0] != '\0' &&
        p->ecl[0] != '\0' &&
        p->pid[0] != '\0';
}

int check_passport2(Passport* p) {
    char *ptr_erreur = NULL;
    int byr = strtol(p->byr, &ptr_erreur, 10);
    if (strlen(p->byr) != 4 || *ptr_erreur != '\0' || byr < 1920 || byr > 2002) {
        return 0;
    }

    ptr_erreur = NULL;
    int iyr = strtol(p->iyr, &ptr_erreur, 10);
    if (strlen(p->iyr) != 4 || *ptr_erreur != '\0' || iyr < 2010 || iyr > 2020) {
        return 0;
    }

    ptr_erreur = NULL;
    int eyr = strtol(p->eyr, &ptr_erreur, 10);
    if (strlen(p->eyr) != 4 || *ptr_erreur != '\0' || eyr < 2020 || eyr > 2030) {
        return 0;
    }

    ptr_erreur = NULL;
    int hgt = strtol(p->hgt, &ptr_erreur, 10);
    if (hgt == 0 || (*ptr_erreur != 'c' && *ptr_erreur != 'i')) {
        return 0;
    }
    if (!strcmp(ptr_erreur, "cm")) {
        if (hgt < 150 || hgt > 193) return 0;
    } else if (!strcmp(ptr_erreur, "in")) {
        if (hgt < 59 || hgt > 76) return 0;
    } else {
        return 0;
    }

    if (strlen(p->hcl) != 7 || p->hcl[0] != '#') {
        return 0;
    }
    for (int i = 1; i < 7; i++) {
        char c = p->hcl[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) {
            return 0;
        }
    }

    const char *valid_ecl[] = {"amb", "blu", "brn", "gry", "grn", "hzl", "oth"};
    int is_valid_ecl = 0;
    for (int i = 0; i < 7; i++) {
        if (!strcmp(p->ecl, valid_ecl[i])) {
            is_valid_ecl = 1;
            break;
        }
    }
    if (!is_valid_ecl) {
        return 0;
    }

    if (strlen(p->pid) != 9) {
        return 0;
    }
    for (int i = 0; i < 9; i++) {
        if (p->pid[i] < '0' || p->pid[i] > '9') {
            return 0;
        }
    }

    return 1;
}

void lire_fichier(FILE* fichier) {
    int res1 = 0;
    int res2 = 0;
    char ligne[2048];
    Passport p;
    reset_passport(&p);
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (ligne[0] == '\n') {
            if(check_passport(&p)){
                res1++;
                res2+= check_passport2(&p);
            }
            reset_passport(&p);
            continue;
        }
        char *token = strtok(ligne, " \n");
        while (token != NULL) {
            char *colon = strchr(token, ':');
            if (colon != NULL) {
                *colon = '\0';
                char *key = token;
                char *value = colon + 1;
                set_field(&p, key, value);
            }
            token = strtok(NULL, " \n");
        }
    }
    if(check_passport(&p)){
        res1++;
        res2+= check_passport2(&p);
    }
    printf("P1 : %d\n",res1);
    printf("P2 : %d\n",res2);
}

int main(void) {
    FILE *fichier;
    fichier = fopen("entree/docday4.txt", "r");
    if (fichier == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    lire_fichier(fichier);
    fclose(fichier);
    return 0;
}