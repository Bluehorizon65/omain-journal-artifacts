#include <stdio.h>

/* Collatz chain lengths for 1..N with a small memo table. */
#define N 3000

static int memo[N + 1];

static int chain(long long n) {
    if (n <= N && memo[n]) return memo[n];
    int len;
    if (n == 1) len = 1;
    else len = 1 + chain((n % 2) ? 3 * n + 1 : n / 2);
    if (n <= N) memo[n] = len;
    return len;
}

int main(void) {
    int best = 1, best_len = 1;
    long long peak_start = 1, peak_val = 1;
    int hist[8] = {0};
    for (int i = 1; i <= N; i++) {
        int l = chain(i);
        if (l > best_len) { best_len = l; best = i; }
        hist[l / 40 < 7 ? l / 40 : 7]++;
        long long x = i, top = i;
        while (x != 1) { x = (x % 2) ? 3 * x + 1 : x / 2; if (x > top) top = x; }
        if (top > peak_val) { peak_val = top; peak_start = i; }
    }
    printf("longest chain below %d starts at %d with %d terms\n", N, best, best_len);
    printf("highest value reached: %lld (start %lld)\n", peak_val, peak_start);
    for (int b = 0; b < 8; b++)
        printf("length %3d-%3s: %d\n", b * 40, b == 7 ? "..." : "", hist[b]);
    printf("chain(27) = %d, chain(97) = %d\n", chain(27), chain(97));
    return 0;
}
