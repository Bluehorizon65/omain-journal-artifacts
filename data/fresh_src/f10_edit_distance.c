#include <stdio.h>
#include <string.h>

static int min3(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

static int dist(const char *a, const char *b) {
    int n = (int)strlen(a), m = (int)strlen(b);
    int d[32][32];
    for (int i = 0; i <= n; i++) d[i][0] = i;
    for (int j = 0; j <= m; j++) d[0][j] = j;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            d[i][j] = min3(d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + (a[i - 1] != b[j - 1]));
    return d[n][m];
}

int main(void) {
    const char *dict[] = {"compile", "complete", "compute", "comply", "compost", "company"};
    const char *queries[] = {"compyle", "computr", "compny", "cmplete"};
    for (int q = 0; q < 4; q++) {
        int best = 0, bd = 1000;
        printf("%-8s:", queries[q]);
        for (int i = 0; i < 6; i++) {
            int d = dist(queries[q], dict[i]);
            printf(" %d", d);
            if (d < bd) { bd = d; best = i; }
        }
        printf("  -> suggest \"%s\" (distance %d)\n", dict[best], bd);
    }
    printf("symmetry check: %d %d\n", dist("kitten", "sitting"), dist("sitting", "kitten"));
    return 0;
}
