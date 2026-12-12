#include <stdio.h>

/* Quickselect (Lomuto partition) for k-th smallest; verify against a full sort. */
static int partition(int *a, int lo, int hi) {
    int pivot = a[hi], i = lo;
    for (int j = lo; j < hi; j++)
        if (a[j] < pivot) { int t = a[i]; a[i] = a[j]; a[j] = t; i++; }
    int t = a[i]; a[i] = a[hi]; a[hi] = t;
    return i;
}

static int select_k(int *a, int n, int k) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int p = partition(a, lo, hi);
        if (p == k) return a[p];
        if (p < k) lo = p + 1; else hi = p - 1;
    }
    return a[lo];
}

int main(void) {
    const int src[] = {42, 17, 93, 8, 61, 25, 77, 3, 50, 34, 88, 12, 69, 41, 56};
    const int n = 15;
    int sorted[15];
    for (int i = 0; i < n; i++) sorted[i] = src[i];
    for (int i = 1; i < n; i++) { int x = sorted[i], j = i - 1; while (j >= 0 && sorted[j] > x) { sorted[j + 1] = sorted[j]; j--; } sorted[j + 1] = x; }
    int agree = 0;
    for (int k = 0; k < n; k++) {
        int a[15];
        for (int i = 0; i < n; i++) a[i] = src[i];
        int v = select_k(a, n, k);
        agree += v == sorted[k];
        printf("k=%2d -> %2d%s\n", k, v, v == sorted[k] ? "" : " (mismatch)");
    }
    int a[15];
    for (int i = 0; i < n; i++) a[i] = src[i];
    printf("median=%d, agreement %d/%d\n", select_k(a, n, n / 2), agree, n);
    return 0;
}
