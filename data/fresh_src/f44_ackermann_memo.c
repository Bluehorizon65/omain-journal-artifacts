#include <stdio.h>

/* Small Ackermann values with a call counter, plus the McCarthy 91 function and Hofstadter Q. */
static long calls;

static long ack(long m, long n) {
    calls++;
    if (m == 0) return n + 1;
    if (n == 0) return ack(m - 1, 1);
    return ack(m - 1, ack(m, n - 1));
}

static int mc91(int n) { return n > 100 ? n - 10 : mc91(mc91(n + 11)); }

static int q[200];
static int hq(int n) {
    if (n <= 2) return 1;
    if (q[n]) return q[n];
    return q[n] = hq(n - hq(n - 1)) + hq(n - hq(n - 2));
}

int main(void) {
    for (long m = 0; m <= 3; m++) {
        printf("m=%ld:", m);
        for (long n = 0; n <= 4; n++) {
            calls = 0;
            long v = ack(m, n);
            printf(" A=%ld(%ld calls)", v, calls);
        }
        printf("\n");
    }
    int all91 = 1;
    for (int n = 0; n <= 100; n++) all91 &= mc91(n) == 91;
    printf("McCarthy91 is 91 for 0..100: %s; mc91(150)=%d\n", all91 ? "yes" : "no", mc91(150));
    printf("Hofstadter Q(1..20):");
    for (int n = 1; n <= 20; n++) printf(" %d", hq(n));
    printf("\nQ(150)=%d\n", hq(150));
    return 0;
}
