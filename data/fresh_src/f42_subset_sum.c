#include <stdio.h>

/* Subset sum by recursion with pruning; count all subsets hitting each target and print one witness. */
static const int W[] = {3, 34, 4, 12, 5, 2, 27, 9, 15, 21};
static const int NW = 10;
static int pick[10], witness[10], have_witness;
static long calls;

static long count(int i, int remaining) {
    calls++;
    if (remaining == 0) {
        if (!have_witness) { for (int k = 0; k < NW; k++) witness[k] = pick[k]; have_witness = 1; }
        return 1;
    }
    if (i == NW || remaining < 0) return 0;
    pick[i] = 1;
    long with = count(i + 1, remaining - W[i]);
    pick[i] = 0;
    return with + count(i + 1, remaining);
}

int main(void) {
    int targets[] = {9, 30, 50, 100, 132, 133};
    for (int t = 0; t < 6; t++) {
        calls = 0; have_witness = 0;
        for (int k = 0; k < NW; k++) pick[k] = 0;
        long c = count(0, targets[t]);
        printf("target %3d: %3ld subsets, %5ld calls", targets[t], c, calls);
        if (have_witness) {
            printf(", e.g.");
            for (int k = 0; k < NW; k++) if (witness[k]) printf(" %d", W[k]);
        }
        printf("\n");
    }
    return 0;
}
