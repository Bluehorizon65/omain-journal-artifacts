#include <stdio.h>

/* Towers of Hanoi: recursive solution, move counts, and a check that no larger disk lands on a smaller one. */
static int peg[3][16], top[3];
static long moves, violations;

static void move_disk(int from, int to) {
    int d = peg[from][--top[from]];
    if (top[to] && peg[to][top[to] - 1] < d) violations++;
    peg[to][top[to]++] = d;
    moves++;
}

static void hanoi(int n, int from, int to, int via, int verbose) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to, verbose);
    if (verbose) printf("  disk %d: %c -> %c\n", n, 'A' + from, 'A' + to);
    move_disk(from, to);
    hanoi(n - 1, via, to, from, verbose);
}

static void setup(int n) {
    top[0] = top[1] = top[2] = 0;
    for (int d = n; d >= 1; d--) peg[0][top[0]++] = d;
    moves = violations = 0;
}

int main(void) {
    setup(3);
    printf("3 disks:\n");
    hanoi(3, 0, 2, 1, 1);
    for (int n = 1; n <= 15; n += 2) {
        setup(n);
        hanoi(n, 0, 2, 1, 0);
        printf("n=%2d moves=%6ld (2^n-1=%6ld) violations=%ld all on C: %s\n", n, moves, (1L << n) - 1,
               violations, top[2] == n ? "yes" : "no");
    }
    return 0;
}
