#include <stdio.h>

/* Dutch national flag partition around a pivot, then sort colours 0/1/2 in one pass. */
static void show(const char *label, const int *a, int n) {
    printf("%-10s", label);
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");
}

static void three_way(int *a, int n, int pivot, int *lt_end, int *gt_start) {
    int lt = 0, i = 0, gt = n - 1;
    while (i <= gt) {
        if (a[i] < pivot) { int t = a[lt]; a[lt] = a[i]; a[i] = t; lt++; i++; }
        else if (a[i] > pivot) { int t = a[gt]; a[gt] = a[i]; a[i] = t; gt--; }
        else i++;
    }
    *lt_end = lt; *gt_start = gt + 1;
}

int main(void) {
    int colours[] = {2, 0, 1, 2, 1, 0, 0, 2, 1, 1, 0, 2, 2, 0};
    int n = 14, a, b;
    show("colours", colours, n);
    three_way(colours, n, 1, &a, &b);
    show("sorted", colours, n);
    printf("zeros=%d ones=%d twos=%d\n", a, b - a, n - b);
    int vals[] = {15, 4, 23, 15, 8, 42, 15, 16, 4, 15};
    show("values", vals, 10);
    three_way(vals, 10, 15, &a, &b);
    show("around 15", vals, 10);
    int ok = 1;
    for (int i = 0; i < 10; i++) {
        if (i < a && vals[i] >= 15) ok = 0;
        if (i >= a && i < b && vals[i] != 15) ok = 0;
        if (i >= b && vals[i] <= 15) ok = 0;
    }
    printf("partition [%d,%d) valid: %s\n", a, b, ok ? "yes" : "no");
    return 0;
}
