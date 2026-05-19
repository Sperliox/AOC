#include <stdio.h>
#include <string.h>

#define MAX_ROWS 130
#define MAX_COLS 150

void parse_input(FILE *file, char grid[MAX_ROWS][MAX_COLS], int *start_i, int *start_j, char *start_dir) {
    char line[MAX_COLS];
    int i = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        for (int j = 0; line[j] != '\0'; j++) {
            grid[i][j] = line[j];
            if (line[j] == '^' || line[j] == 'v' || line[j] == '<' || line[j] == '>') {
                *start_i = i;
                *start_j = j;
                *start_dir = line[j];
            }
        }
        i++;
    }
}

void turn_right(char *direction) {
    if (*direction == '^') {
        *direction = '>';
    } else if (*direction == '>') {
        *direction = 'v';
    } else if (*direction == 'v') {
        *direction = '<';
    } else if (*direction == '<') {
        *direction = '^';
    }
}

void move(int *i, int *j, char direction) {
    if (direction == '^') {
        (*i)--;
    } else if (direction == '>') {
        (*j)++;
    } else if (direction == 'v') {
        (*i)++;
    } else if (direction == '<') {
        (*j)--;
    }
}

int simulate_guard(char grid[MAX_ROWS][MAX_COLS], int start_i, int start_j, char start_dir) {
    int visited_count = 0;
    int visited[MAX_ROWS][MAX_COLS] = {0};
    int i = start_i, j = start_j;
    char direction = start_dir;
    while (1) {
        if (!visited[i][j]) {
            visited[i][j] = 1;
            visited_count++;
        }
        int next_i = i, next_j = j;
        move(&next_i, &next_j, direction);
        if (next_i < 0 || next_i >= MAX_ROWS || next_j < 0 || next_j >= MAX_COLS) {
            break;
        }
        if (grid[next_i][next_j] == '#') {
            turn_right(&direction);
        } else {
            i = next_i;
            j = next_j;
            if (grid[i][j] == '.') {
                grid[i][j] = 'X';
            }
        }
    }
    return visited_count;
}

int test_loop(char grid[MAX_ROWS][MAX_COLS], int start_i, int start_j, char start_dir, int obs_i, int obs_j) {
    int visited[MAX_ROWS][MAX_COLS][4] = {{{0}}};
    char direction_map[4] = {'^', '>', 'v', '<'};
    int i = start_i, j = start_j;
    char direction = start_dir;
    grid[obs_i][obs_j] = '#';
    while (1) {
        int dir_idx = strchr(direction_map, direction) - direction_map;
        if (visited[i][j][dir_idx]) {
            grid[obs_i][obs_j] = '.'; 
            return 1;
        }
        visited[i][j][dir_idx] = 1;
        int next_i = i, next_j = j;
        move(&next_i, &next_j, direction);
        if (next_i < 0 || next_i >= MAX_ROWS || next_j < 0 || next_j >= MAX_COLS) {
            grid[obs_i][obs_j] = '.';
            return 0;
        }
        if (grid[next_i][next_j] == '#') {
            turn_right(&direction);
        } else {
            i = next_i;
            j = next_j;
        }
    }
}

int simulate_obstacle(char grid[MAX_ROWS][MAX_COLS], int start_i, int start_j, char start_dir) {
    int nb = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 'X' && (i!=start_i || j!= start_j)) {
                char grid_copy[MAX_ROWS][MAX_COLS];
                for (int i2 = 0; i2 < MAX_ROWS; i2++) {
                    for (int j2 = 0; j2 < MAX_COLS; j2++) {
                        grid_copy[i2][j2] = grid[i2][j2];
                    }
                }
                if (test_loop(grid_copy, start_i, start_j, start_dir, i, j)) {
                    nb++;
                }
            }
        }
    }
    return nb;
}

int main(void) {
    FILE *file = fopen("entree/docday6.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    char grid[MAX_ROWS][MAX_COLS];
    int start_i = 0;
    int start_j = 0; 
    char start_dir = 'a';
    parse_input(file, grid, &start_i, &start_j, &start_dir);
    int visited_count = simulate_guard(grid, start_i, start_j, start_dir);
    printf("P1 : %d\n", visited_count);
    int obstacle_count = simulate_obstacle(grid, start_i, start_j, start_dir);
    printf("P2 : %d\n", obstacle_count);
    fclose(file);
    return 0;
}
