#include <stdio.h>

/* Lexicographic permutations by recursion; derangement count; k-th permutation by factorial base. */
static int used[8], cur[8], total, derange;

static void permute(int n, int depth, int print_limit) {
    if (depth == n) {
        int fixed = 0;
        for (int i = 0; i < n; i++) fixed += cur[i] == i + 1;
        if (!fixed) derange++;
        if (total < print_limit) {
            for (int i = 0; i < n; i++) printf("%d", cur[i]);
            printf(total % 6 == 5 ? "\n" : " ");
        }
        total++;
        return;
    }
    for (int v = 1; v <= n; v++) {
        if (used[v]) continue;
        used[v] = 1; cur[depth] = v;
        permute(n, depth + 1, print_limit);
        used[v] = 0;
    }
}

static void kth(int n, long k, char *out) {
    long f[10] = {1};
    for (int i = 1; i < 10; i++) f[i] = f[i - 1] * i;
    int avail[10];
    for (int i = 0; i < n; i++) avail[i] = i + 1;
    int m = n;
    for (int i = 0; i < n; i++) {
        long idx = k / f[n - 1 - i];
        k %= f[n - 1 - i];
        out[i] = (char)('0' + avail[idx]);
        for (long j = idx; j < m - 1; j++) avail[j] = avail[j + 1];
        m--;
    }
    out[n] = '\0';
}

int main(void) {
    permute(4, 0, 24);
    for (int n = 2; n <= 7; n++) {
        total = derange = 0;
        permute(n, 0, 0);
        printf("n=%d permutations=%d derangements=%d\n", n, total, derange);
    }
    char buf[12];
    long ks[] = {0, 1, 100, 1000, 5039};
    for (int i = 0; i < 5; i++) { kth(7, ks[i], buf); printf("permutation #%ld of 1..7: %s\n", ks[i], buf); }
    return 0;
}
