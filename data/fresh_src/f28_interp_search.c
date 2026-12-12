#include <stdio.h>

/* Interpolation search vs binary search: probe counts on uniform and skewed data. */
#define N 1000

static int bin_probes(const long *a, int n, long x) {
    int lo = 0, hi = n - 1, probes = 0;
    while (lo <= hi) {
        int m = lo + (hi - lo) / 2;
        probes++;
        if (a[m] == x) return probes;
        if (a[m] < x) lo = m + 1; else hi = m - 1;
    }
    return -probes;
}

static int interp_probes(const long *a, int n, long x) {
    int lo = 0, hi = n - 1, probes = 0;
    while (lo <= hi && x >= a[lo] && x <= a[hi]) {
        int m = (a[hi] == a[lo]) ? lo : lo + (int)((double)(x - a[lo]) * (hi - lo) / (a[hi] - a[lo]));
        probes++;
        if (a[m] == x) return probes;
        if (a[m] < x) lo = m + 1; else hi = m - 1;
    }
    return -probes;
}

int main(void) {
    static long uni[N], skew[N];
    for (int i = 0; i < N; i++) { uni[i] = 7L * i + 3; skew[i] = (long)i * i * i; }
    const char *names[] = {"uniform", "cubic"};
    long *sets[] = {uni, skew};
    for (int s = 0; s < 2; s++) {
        long tb = 0, ti = 0;
        int worst_b = 0, worst_i = 0;
        for (int i = 0; i < N; i += 7) {
            int b = bin_probes(sets[s], N, sets[s][i]), p = interp_probes(sets[s], N, sets[s][i]);
            tb += b; ti += p;
            if (b > worst_b) worst_b = b;
            if (p > worst_i) worst_i = p;
        }
        printf("%-8s binary total=%4ld worst=%2d | interpolation total=%4ld worst=%3d\n", names[s], tb, worst_b, ti, worst_i);
    }
    printf("missing key: binary %d, interpolation %d\n", bin_probes(uni, N, 5), interp_probes(uni, N, 5));
    return 0;
}
