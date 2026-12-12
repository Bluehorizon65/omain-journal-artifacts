#include <stdio.h>

/* Digital root, multiplicative persistence, digit reversal and Armstrong numbers. */
static int digital_root(long n) {
    while (n >= 10) {
        long s = 0;
        while (n) { s += n % 10; n /= 10; }
        n = s;
    }
    return (int)n;
}

static int persistence(long n) {
    int steps = 0;
    while (n >= 10) {
        long p = 1;
        while (n) { p *= n % 10; n /= 10; }
        n = p;
        steps++;
    }
    return steps;
}

static long reverse(long n) {
    long r = 0;
    while (n) { r = r * 10 + n % 10; n /= 10; }
    return r;
}

int main(void) {
    long samples[] = {39, 999, 277777788888899L, 6788, 123456789, 10};
    for (int i = 0; i < 6; i++)
        printf("%17ld root=%d persistence=%d reversed=%ld\n", samples[i], digital_root(samples[i]),
               persistence(samples[i]), reverse(samples[i]));
    printf("Armstrong numbers < 100000:");
    for (long n = 1; n < 100000; n++) {
        int d = 0;
        for (long t = n; t; t /= 10) d++;
        long s = 0;
        for (long t = n; t; t /= 10) {
            long pw = 1;
            for (int k = 0; k < d; k++) pw *= t % 10;
            s += pw;
        }
        if (s == n) printf(" %ld", n);
    }
    printf("\n");
    return 0;
}
