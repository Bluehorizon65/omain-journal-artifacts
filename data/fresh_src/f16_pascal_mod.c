#include <stdio.h>

/* Pascal's triangle: row sums, entries mod 2 (Sierpinski pattern), central binomials. */
#define R 16

int main(void) {
    unsigned long long t[R][R] = {{0}};
    for (int n = 0; n < R; n++) {
        t[n][0] = t[n][n] = 1;
        for (int k = 1; k < n; k++) t[n][k] = t[n - 1][k - 1] + t[n - 1][k];
    }
    for (int n = 0; n < R; n++) {
        printf("%*s", R - n, "");
        for (int k = 0; k <= n; k++) putchar(t[n][k] % 2 ? '*' : ' '), putchar(' ');
        printf("\n");
    }
    for (int n = 0; n < R; n += 3) {
        unsigned long long s = 0;
        for (int k = 0; k <= n; k++) s += t[n][k];
        printf("row %2d sum %6llu  central %llu\n", n, s, t[n][n / 2]);
    }
    int odd_total = 0;
    for (int n = 0; n < R; n++)
        for (int k = 0; k <= n; k++) odd_total += (int)(t[n][k] % 2);
    printf("odd entries in first %d rows: %d\n", R, odd_total);
    int div5 = 0;
    for (int n = 0; n < R; n++)
        for (int k = 0; k <= n; k++) div5 += t[n][k] % 5 == 0;
    printf("entries divisible by 5: %d\n", div5);
    return 0;
}
