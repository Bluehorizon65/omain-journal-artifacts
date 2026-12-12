#include <stdio.h>
#include <string.h>

/* Stable merge sort of records by department, preserving insertion order for ties. */
struct rec { char name[12]; char dept[8]; int seq; };

static void msort(struct rec *a, struct rec *t, int lo, int hi) {
    if (hi - lo < 2) return;
    int m = (lo + hi) / 2;
    msort(a, t, lo, m);
    msort(a, t, m, hi);
    int i = lo, j = m, k = lo;
    while (i < m && j < hi) t[k++] = (strcmp(a[j].dept, a[i].dept) < 0) ? a[j++] : a[i++];
    while (i < m) t[k++] = a[i++];
    while (j < hi) t[k++] = a[j++];
    memcpy(a + lo, t + lo, (size_t)(hi - lo) * sizeof *a);
}

int main(void) {
    struct rec r[] = {
        {"Okafor", "ops", 0}, {"Lindqvist", "dev", 0}, {"Tanaka", "qa", 0}, {"Moreau", "dev", 0},
        {"Ibrahim", "ops", 0}, {"Novak", "hr", 0}, {"Silva", "qa", 0}, {"Chen", "dev", 0},
        {"Haddad", "hr", 0}, {"Kowalski", "ops", 0},
    };
    int n = 10;
    for (int i = 0; i < n; i++) r[i].seq = i;
    struct rec tmp[10];
    msort(r, tmp, 0, n);
    int stable = 1;
    for (int i = 0; i < n; i++) {
        if (i && strcmp(r[i].dept, r[i - 1].dept) == 0 && r[i].seq < r[i - 1].seq) stable = 0;
        printf("%-4s %-10s (arrived #%d)\n", r[i].dept, r[i].name, r[i].seq);
    }
    printf("stable: %s\n", stable ? "yes" : "no");
    return 0;
}
