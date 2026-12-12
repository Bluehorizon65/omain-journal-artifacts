#include <stdio.h>

/* Count inversions with merge sort and check against the O(n^2) definition. */
static long merge_count(int *a, int *tmp, int lo, int hi) {
    if (hi - lo < 2) return 0;
    int mid = (lo + hi) / 2;
    long inv = merge_count(a, tmp, lo, mid) + merge_count(a, tmp, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else { tmp[k++] = a[j++]; inv += mid - i; }
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    for (k = lo; k < hi; k++) a[k] = tmp[k];
    return inv;
}

static long brute(const int *a, int n) {
    long c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) c += a[i] > a[j];
    return c;
}

int main(void) {
    int data[5][10] = {
        {1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
        {10, 9, 8, 7, 6, 5, 4, 3, 2, 1},
        {3, 1, 4, 1, 5, 9, 2, 6, 5, 3},
        {2, 7, 1, 8, 2, 8, 1, 8, 2, 8},
        {5, 5, 5, 5, 5, 1, 1, 1, 1, 1},
    };
    int tmp[10];
    for (int r = 0; r < 5; r++) {
        long b = brute(data[r], 10);
        long m = merge_count(data[r], tmp, 0, 10);
        printf("row %d: inversions=%2ld (brute %2ld) sorted:", r, m, b);
        for (int i = 0; i < 10; i++) printf(" %d", data[r][i]);
        printf("\n");
    }
    return 0;
}
