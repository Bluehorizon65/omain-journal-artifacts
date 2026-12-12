#include <stdio.h>

/* lower_bound / upper_bound on a sorted array with duplicates; equal-range sizes. */
static int lower(const int *a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] < x) lo = m + 1; else hi = m; }
    return lo;
}

static int upper(const int *a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] <= x) lo = m + 1; else hi = m; }
    return lo;
}

int main(void) {
    int a[] = {1, 2, 2, 2, 4, 5, 5, 7, 9, 9, 9, 9, 12, 15, 15};
    int n = (int)(sizeof a / sizeof a[0]);
    int queries[] = {0, 1, 2, 3, 5, 9, 10, 15, 16};
    printf("  x  lower upper count\n");
    int total = 0;
    for (int i = 0; i < 9; i++) {
        int l = lower(a, n, queries[i]), u = upper(a, n, queries[i]);
        total += u - l;
        printf("%3d  %5d %5d %5d\n", queries[i], l, u, u - l);
    }
    printf("sum of counts: %d\n", total);
    /* integer square root via binary search on the answer */
    long targets[] = {0, 1, 15, 16, 1000000, 2147395599L};
    for (int i = 0; i < 6; i++) {
        long lo = 0, hi = 1L << 32;
        while (lo < hi) { long m = (lo + hi + 1) / 2; if (m * m <= targets[i]) lo = m; else hi = m - 1; }
        printf("isqrt(%ld) = %ld\n", targets[i], lo);
    }
    return 0;
}
