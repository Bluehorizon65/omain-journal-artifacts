#include <stdio.h>

/* Two-pointer search on a sorted array: pairs with a given sum, closest pair, triplets summing to zero. */
int main(void) {
    int a[] = {-9, -7, -4, -2, 0, 1, 3, 5, 6, 8, 11, 14};
    int n = 12;
    int targets[] = {4, 10, 25, -11, 100};
    for (int t = 0; t < 5; t++) {
        int i = 0, j = n - 1, found = 0;
        printf("sum %4d:", targets[t]);
        while (i < j) {
            int s = a[i] + a[j];
            if (s == targets[t]) { printf(" (%d,%d)", a[i], a[j]); found++; i++; j--; }
            else if (s < targets[t]) i++;
            else j--;
        }
        printf("%s\n", found ? "" : " none");
    }
    int bi = 0, bj = n - 1, best = 1 << 30;
    for (int i = 0, j = n - 1; i < j;) {
        int s = a[i] + a[j], d = s < 0 ? -s : s;
        if (d < best) { best = d; bi = i; bj = j; }
        if (s < 0) i++; else j--;
    }
    printf("pair closest to zero: %d + %d\n", a[bi], a[bj]);
    int triplets = 0;
    for (int k = 0; k < n - 2; k++) {
        int i = k + 1, j = n - 1;
        while (i < j) {
            int s = a[k] + a[i] + a[j];
            if (s == 0) { printf("triplet %d %d %d\n", a[k], a[i], a[j]); triplets++; i++; j--; }
            else if (s < 0) i++;
            else j--;
        }
    }
    printf("%d zero-sum triplets\n", triplets);
    return 0;
}
