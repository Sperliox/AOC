#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROWS 200
#define MAX_COLS 200

int ligne, collone;

char grid[MAX_ROWS][MAX_COLS];

int directions[8][2] = {
    {0, 1},    
    {0, -1},   
    {1, 0},    
    {-1, 0},   
    {1, 1},    
    {1, -1},  
    {-1, 1},   
    {-1, -1}   
};


int match_patern(int dc, int dl) {
    if (dc + 2 >= ligne || dl + 2 >= collone) {
        return 0;
    }
    bool match_mas_mas = (grid[dc][dl] == 'M' &&
                          grid[dc + 1][dl + 1] == 'A' &&
                          grid[dc + 2][dl + 2] == 'S' &&
                          grid[dc + 2][dl] == 'M' &&
                          grid[dc][dl + 2] == 'S');

    bool match_mas_sam = (grid[dc][dl] == 'M' &&
                          grid[dc + 1][dl + 1] == 'A' &&
                          grid[dc + 2][dl + 2] == 'S' &&
                          grid[dc + 2][dl] == 'S' &&
                          grid[dc][dl + 2] == 'M');

    bool match_sam_mas = (grid[dc][dl] == 'S' &&
                          grid[dc + 1][dl + 1] == 'A' &&
                          grid[dc + 2][dl + 2] == 'M' &&
                          grid[dc + 2][dl] == 'M' &&
                          grid[dc][dl + 2] == 'S');

    bool match_sam_sam = (grid[dc][dl] == 'S' &&
                          grid[dc + 1][dl + 1] == 'A' &&
                          grid[dc + 2][dl + 2] == 'M' &&
                          grid[dc + 2][dl] == 'S' &&
                          grid[dc][dl + 2] == 'M');
    
    return match_mas_mas || match_mas_sam || match_sam_mas || match_sam_sam;
}

int count_xmas_occurrences2(){
    int count = 0;
    for (int r = 0; r < ligne-2; r++) {
        for (int c = 0; c < collone-2; c++) {
            if (match_patern(r,c)) {
                count++;
            }
        }
    }
    return count;
}

int search_in_direction(int dc, int dl, int d_row, int d_col) {
    const char *target = "XMAS";
    for (int i = 0; i < 4; i++) {
        int r = dc + i * d_row;
        int c = dl + i * d_col;
        if (r < 0 || r >= ligne || c < 0 || c >= collone || grid[r][c] != target[i]) {
            return 0;
        }
    }
    return 1;
}

int count_xmas_occurrences(){
    int count = 0;
    for (int r = 0; r < ligne; r++) {
        for (int c = 0; c < collone; c++) {
            for (int d = 0; d < 8; d++) {
                if (search_in_direction(r, c, directions[d][0], directions[d][1])) {
                    count++;
                }
            }
        }
    }
    return count;
}

int main() {
    FILE *file = fopen("entree/docday4.txt", "r");
    if (file == NULL) {
        printf("Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    ligne = 0;
    while (fgets(grid[ligne], MAX_COLS, file)) {
        grid[ligne][strcspn(grid[ligne], "\n")] = '\0';
        ligne++;
    }
    fclose(file);
    collone = strlen(grid[0]);
    int res1 = count_xmas_occurrences();
    int res2 = count_xmas_occurrences2();
    printf("P1 : %d\n", res1);
    printf("P2 : %d\n", res2);;

    return 0;
}
