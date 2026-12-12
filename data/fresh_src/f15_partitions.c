#include <stdio.h>

/* Integer partitions p(n), partitions into distinct parts, and into odd parts. */
#define M 60

int main(void) {
    unsigned long long p[M + 1] = {0}, d[M + 1] = {0}, o[M + 1] = {0};
    p[0] = d[0] = o[0] = 1;
    for (int k = 1; k <= M; k++)
        for (int n = k; n <= M; n++) p[n] += p[n - k];
    for (int k = 1; k <= M; k++)
        for (int n = M; n >= k; n--) d[n] += d[n - k];
    for (int k = 1; k <= M; k += 2)
        for (int n = k; n <= M; n++) o[n] += o[n - k];
    printf("  n        p(n)   distinct      odd\n");
    for (int n = 0; n <= M; n += 5)
        printf("%3d %11llu %10llu %8llu\n", n, p[n], d[n], o[n]);
    int same = 1;
    for (int n = 0; n <= M; n++)
        if (d[n] != o[n]) same = 0;
    printf("Euler identity distinct == odd for n <= %d: %s\n", M, same ? "holds" : "fails");
    /* enumerate partitions of 7 explicitly */
    int parts[8], cnt = 0;
    int k = 0;
    parts[0] = 7;
    for (;;) {
        cnt++;
        int rem = 0;
        while (k >= 0 && parts[k] == 1) { rem++; k--; }
        if (k < 0) break;
        parts[k]--; rem++;
        while (rem > parts[k]) { parts[k + 1] = parts[k]; rem -= parts[k]; k++; }
        parts[++k] = rem;
    }
    printf("enumerated partitions of 7: %d (table says %llu)\n", cnt, p[7]);
    return 0;
}
