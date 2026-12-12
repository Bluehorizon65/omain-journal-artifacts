#include <stdio.h>
#include <string.h>

/* Sieve primes below 200000 and study gaps, twins and the last-digit distribution. */
#define LIM 200000

static unsigned char comp[LIM];

int main(void) {
    memset(comp, 0, sizeof comp);
    comp[0] = comp[1] = 1;
    for (long i = 2; i * i < LIM; i++)
        if (!comp[i])
            for (long j = i * i; j < LIM; j += i) comp[j] = 1;
    int count = 0, twins = 0, maxgap = 0, gap_at = 0, prev = 0;
    int last[10] = {0};
    int gaps[8] = {0};
    for (int n = 2; n < LIM; n++) {
        if (comp[n]) continue;
        count++;
        last[n % 10]++;
        if (prev) {
            int gp = n - prev;
            if (gp == 2) twins++;
            if (gp > maxgap) { maxgap = gp; gap_at = prev; }
            if (gp / 2 < 8) gaps[gp / 2]++;
        }
        prev = n;
    }
    printf("primes below %d: %d, twin pairs: %d\n", LIM, count, twins);
    printf("largest gap %d after %d\n", maxgap, gap_at);
    for (int d = 0; d < 10; d++)
        if (last[d]) printf("ending in %d: %d\n", d, last[d]);
    for (int k = 1; k < 8; k++) printf("gap %2d: %d\n", 2 * k, gaps[k]);
    return 0;
}
