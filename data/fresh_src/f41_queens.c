#include <stdio.h>

/* N-queens with bitmasks: solution counts for N=1..10 and the first board for N=6. */
static long solve(int n, int row, unsigned cols, unsigned d1, unsigned d2, int *place, int *shown) {
    if (row == n) {
        if (!*shown) {
            *shown = 1;
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) putchar(place[r] == c ? 'Q' : '.');
                putchar('\n');
            }
        }
        return 1;
    }
    long count = 0;
    unsigned all = (1u << n) - 1;
    unsigned free_ = all & ~(cols | d1 | d2);
    while (free_) {
        unsigned bit = free_ & -free_;
        free_ ^= bit;
        int c = __builtin_ctz(bit);
        place[row] = c;
        count += solve(n, row + 1, cols | bit, ((d1 | bit) << 1) & all, (d2 | bit) >> 1, place, shown);
    }
    return count;
}

int main(void) {
    int place[16];
    for (int n = 1; n <= 10; n++) {
        int shown = (n != 6);
        long s = solve(n, 0, 0, 0, 0, place, &shown);
        printf("N=%2d solutions=%ld\n", n, s);
    }
    return 0;
}
