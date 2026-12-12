#include <stdio.h>

static unsigned gcd(unsigned a, unsigned b) {
    while (b) { unsigned t = a % b; a = b; b = t; }
    return a;
}

static unsigned long long lcm(unsigned a, unsigned b) {
    return (unsigned long long)a / gcd(a, b) * b;
}

/* Extended Euclid: returns g and x,y with a*x + b*y = g. */
static long ext(long a, long b, long *x, long *y) {
    if (b == 0) { *x = 1; *y = 0; return a; }
    long x1, y1, g = ext(b, a % b, &x1, &y1);
    *x = y1; *y = x1 - (a / b) * y1;
    return g;
}

int main(void) {
    unsigned v[] = {12, 18, 35, 49, 64, 81};
    printf("      ");
    for (int j = 0; j < 6; j++) printf("%5u", v[j]);
    printf("\n");
    for (int i = 0; i < 6; i++) {
        printf("%5u ", v[i]);
        for (int j = 0; j < 6; j++) printf("%5u", gcd(v[i], v[j]));
        printf("\n");
    }
    unsigned long long l = 1;
    for (unsigned k = 1; k <= 20; k++) l = lcm((unsigned)l, k) ;
    printf("lcm(1..20) = %llu\n", l);
    long pairs[][2] = {{240, 46}, {17, 5}, {99, 78}};
    for (int i = 0; i < 3; i++) {
        long x, y, g = ext(pairs[i][0], pairs[i][1], &x, &y);
        printf("%ld*%ld + %ld*%ld = %ld\n", pairs[i][0], x, pairs[i][1], y, g);
    }
    return 0;
}
