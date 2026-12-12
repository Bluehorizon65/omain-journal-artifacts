#include <stdio.h>
#include <stdlib.h>

/* Exact rational arithmetic: harmonic numbers and a continued fraction for sqrt(2). */
struct frac { long long n, d; };

static long long g(long long a, long long b) {
    a = llabs(a); b = llabs(b);
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

static struct frac norm(struct frac f) {
    long long k = g(f.n, f.d);
    if (f.d < 0) k = -k;
    f.n /= k; f.d /= k;
    return f;
}

static struct frac add(struct frac a, struct frac b) {
    struct frac r = {a.n * b.d + b.n * a.d, a.d * b.d};
    return norm(r);
}

static struct frac mul(struct frac a, struct frac b) {
    struct frac r = {a.n * b.n, a.d * b.d};
    return norm(r);
}

int main(void) {
    struct frac h = {0, 1};
    for (int k = 1; k <= 12; k++) {
        struct frac t = {1, k};
        h = add(h, t);
        printf("H(%2d) = %lld/%lld\n", k, h.n, h.d);
    }
    /* sqrt(2) convergents: x -> 1 + 1/(1 + x) */
    struct frac x = {1, 1};
    for (int i = 0; i < 10; i++) {
        struct frac den = add((struct frac){1, 1}, x);
        x = add((struct frac){1, 1}, (struct frac){den.d, den.n});
        printf("convergent %d: %lld/%lld = %.10f\n", i + 1, x.n, x.d, (double)x.n / x.d);
    }
    struct frac p = mul((struct frac){3, 4}, (struct frac){-8, 9});
    printf("3/4 * -8/9 = %lld/%lld\n", p.n, p.d);
    return 0;
}
