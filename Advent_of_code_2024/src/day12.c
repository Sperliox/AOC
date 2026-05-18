#include <stdio.h>
#include <string.h>

#define MAX_ROWS 200
#define MAX_COLS 200

typedef struct {
    int x, y;
} Point;

typedef struct {
    int area;
    int perimeter;
    int sides;
} Region;

int rows, cols;
char grid[MAX_ROWS][MAX_COLS];
int visited[MAX_ROWS][MAX_COLS];
int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
int is_valid(int x, int y, char plant) {
    return x >= 0 && x < rows && y >= 0 && y < cols && !visited[x][y] && grid[x][y] == plant;
}

void bfs(int start_x, int start_y, char plant, Region *region) {
    Point queue[MAX_ROWS * MAX_COLS];
    int front = 0, rear = 0;
    queue[rear++] = (Point){start_x, start_y};
    visited[start_x][start_y] = 1;
    region->area = 0;
    region->perimeter = 0;
    region->sides = 0;
    while (front < rear) {
        Point p = queue[front++];
        int x = p.x, y = p.y;
        region->area++;
        for (int i = 0; i < 4; i++) {
            int nx = x + directions[i][0];
            int ny = y + directions[i][1];
            if (nx < 0 || nx >= rows || ny < 0 || ny >= cols || grid[nx][ny] != plant) {
                region->perimeter++;
                if (directions[i][0] != 0 || directions[i][1] != 0) {
                    region->sides++;
                }
            } else if (!visited[nx][ny]) {
                visited[nx][ny] = 1;
                queue[rear++] = (Point){nx, ny};
            }
        }
    }
}

void calculate_prices() {
    int price_p1 = 0, price_p2 = 0;
    for (int x = 0; x < rows; x++) {
        for (int y = 0; y < cols; y++) {
            if (!visited[x][y]) {
                char plant = grid[x][y];
                Region region = {0, 0, 0};
                bfs(x, y, plant, &region);
                price_p1 += region.area * region.perimeter;
                price_p2 += region.area * region.sides;
            }
        }
    }
    printf("P1: %d\n", price_p1);
    printf("P2: %d\n", price_p2);
}

int main() {
    FILE *file = fopen("entree/docday12.txt", "r");
    if (file == NULL) {
        printf("Could not open file\n");
        return 1;
    }   
    rows = 0;
    while (fgets(grid[rows], MAX_COLS, file)) {
        grid[rows][strcspn(grid[rows], "\n")] = '\0';
        rows++;
    }
    cols = strlen(grid[0]);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            visited[i][j] = 0;
        }
    }
    calculate_prices();
    fclose(file);
    return 0;
}
