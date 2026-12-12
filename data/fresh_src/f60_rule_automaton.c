#include <stdio.h>
#include <string.h>

/* Elementary cellular automata (rules 30, 90, 110) on a wrapped row; print generations and live counts. */
#define W 48
#define GENS 16

static void run(int rule) {
    char row[W + 1], next[W + 1];
    memset(row, '.', W);
    row[W] = next[W] = '\0';
    row[W / 2] = '#';
    printf("rule %d\n", rule);
    int total = 0, first_repeat = -1;
    char seen[GENS][W + 1];
    for (int g = 0; g < GENS; g++) {
        int live = 0;
        for (int i = 0; i < W; i++) live += row[i] == '#';
        total += live;
        printf("%s %2d\n", row, live);
        for (int k = 0; k < g && first_repeat < 0; k++)
            if (strcmp(seen[k], row) == 0) first_repeat = g;
        strcpy(seen[g], row);
        for (int i = 0; i < W; i++) {
            int l = row[(i + W - 1) % W] == '#', c = row[i] == '#', r = row[(i + 1) % W] == '#';
            next[i] = (rule >> (l << 2 | c << 1 | r) & 1) ? '#' : '.';
        }
        memcpy(row, next, W);
    }
    printf("live cells over %d generations: %d, first repeated row at gen %d\n\n", GENS, total, first_repeat);
}

int main(void) {
    run(30);
    run(90);
    run(110);
    return 0;
}
