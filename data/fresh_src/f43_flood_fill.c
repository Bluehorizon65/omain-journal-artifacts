#include <stdio.h>

/* Recursive flood fill: label connected regions on a character map and report their sizes. */
#define H 10
#define W 24

static char map[H][W + 1] = {
    "~~~~~~..##....~~~~~~~~~~",
    "~~~~....##.....~~~~..~~~",
    "~~~.....###.......~....~",
    "~~......###............~",
    "##########.....###......",
    "....~~~........###..~~..",
    "...~~~~~.......###.~~~~.",
    "....~~~.....#######.~~..",
    "~...........#.....#.....",
    "~~~.........#######...~~",
};
static int label[H][W];

static int fill(int r, int c, char kind, int id) {
    if (r < 0 || r >= H || c < 0 || c >= W) return 0;
    if (label[r][c] || map[r][c] != kind) return 0;
    label[r][c] = id;
    return 1 + fill(r + 1, c, kind, id) + fill(r - 1, c, kind, id) + fill(r, c + 1, kind, id) + fill(r, c - 1, kind, id);
}

int main(void) {
    const char kinds[] = {'~', '.', '#'};
    const char *names[] = {"water", "land", "wall"};
    int id = 0;
    for (int k = 0; k < 3; k++) {
        int regions = 0, biggest = 0;
        for (int r = 0; r < H; r++)
            for (int c = 0; c < W; c++)
                if (!label[r][c] && map[r][c] == kinds[k]) {
                    int sz = fill(r, c, kinds[k], ++id);
                    regions++;
                    if (sz > biggest) biggest = sz;
                }
        printf("%-5s: %d region(s), largest %d cells\n", names[k], regions, biggest);
    }
    printf("total regions %d\n", id);
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) putchar('A' + (label[r][c] - 1) % 26);
        putchar('\n');
    }
    return 0;
}
