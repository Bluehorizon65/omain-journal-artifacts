#include <stdio.h>

/* Counting sort of exam scores, then percentile ranks and a grade histogram. */
#define N 40

int main(void) {
    int scores[N];
    unsigned s = 12345;
    for (int i = 0; i < N; i++) { s = s * 1103515245u + 12345u; scores[i] = 40 + (int)((s >> 16) % 61); }
    int count[101] = {0};
    for (int i = 0; i < N; i++) count[scores[i]]++;
    int sorted[N], k = 0;
    for (int v = 0; v <= 100; v++)
        for (int c = 0; c < count[v]; c++) sorted[k++] = v;
    printf("sorted:");
    for (int i = 0; i < N; i++) printf(" %d", sorted[i]);
    printf("\nmin=%d max=%d median=%.1f\n", sorted[0], sorted[N - 1], (sorted[N / 2 - 1] + sorted[N / 2]) / 2.0);
    const char *band[] = {"F", "D", "C", "B", "A"};
    int hist[5] = {0};
    for (int i = 0; i < N; i++) {
        int g = sorted[i] >= 90 ? 4 : sorted[i] >= 80 ? 3 : sorted[i] >= 70 ? 2 : sorted[i] >= 60 ? 1 : 0;
        hist[g]++;
    }
    for (int g = 4; g >= 0; g--) {
        printf("%s %2d ", band[g], hist[g]);
        for (int i = 0; i < hist[g]; i++) putchar('#');
        putchar('\n');
    }
    int probe[] = {55, 70, 85, 100};
    for (int i = 0; i < 4; i++) {
        int below = 0;
        for (int v = 0; v < probe[i]; v++) below += count[v];
        printf("score %3d beats %5.1f%%\n", probe[i], 100.0 * below / N);
    }
    return 0;
}
