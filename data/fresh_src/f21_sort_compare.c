#include <stdio.h>
#include <string.h>

/* Insertion sort vs Shell sort on the same data: count comparisons and moves. */
#define N 200

static unsigned seed = 2463534242u;
static unsigned next(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }

static void insertion(int *a, int n, long *cmp, long *mov) {
    for (int i = 1; i < n; i++) {
        int x = a[i], j = i - 1;
        while (j >= 0 && (++*cmp, a[j] > x)) { a[j + 1] = a[j]; j--; ++*mov; }
        a[j + 1] = x;
    }
}

static void shell(int *a, int n, long *cmp, long *mov) {
    for (int gap = n / 2; gap > 0; gap /= 2)
        for (int i = gap; i < n; i++) {
            int x = a[i], j = i;
            while (j >= gap && (++*cmp, a[j - gap] > x)) { a[j] = a[j - gap]; j -= gap; ++*mov; }
            a[j] = x;
        }
}

static int sorted(const int *a, int n) {
    for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return 0;
    return 1;
}

int main(void) {
    int base[N], a[N];
    for (int i = 0; i < N; i++) base[i] = (int)(next() % 1000);
    const char *names[] = {"random", "sorted", "reversed"};
    for (int c = 0; c < 3; c++) {
        int src[N];
        memcpy(src, base, sizeof src);
        if (c >= 1) { long x = 0, y = 0; insertion(src, N, &x, &y); }
        if (c == 2) for (int i = 0; i < N / 2; i++) { int t = src[i]; src[i] = src[N - 1 - i]; src[N - 1 - i] = t; }
        long ci = 0, mi = 0, cs = 0, ms = 0;
        memcpy(a, src, sizeof a); insertion(a, N, &ci, &mi); int ok1 = sorted(a, N);
        memcpy(a, src, sizeof a); shell(a, N, &cs, &ms); int ok2 = sorted(a, N);
        printf("%-8s insertion cmp=%6ld mov=%6ld %s | shell cmp=%5ld mov=%5ld %s\n",
               names[c], ci, mi, ok1 ? "ok" : "BAD", cs, ms, ok2 ? "ok" : "BAD");
    }
    return 0;
}
