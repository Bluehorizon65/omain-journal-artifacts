#include <stdio.h>

/* Reflected Gray code: encode, decode, and check that neighbours differ in exactly one bit. */
static unsigned to_gray(unsigned n) { return n ^ (n >> 1); }

static unsigned from_gray(unsigned g) {
    unsigned n = 0;
    for (; g; g >>= 1) n ^= g;
    return n;
}

static void bits(unsigned v, int w, char *out) {
    for (int i = w - 1; i >= 0; i--) *out++ = (char)('0' + ((v >> i) & 1u));
    *out = '\0';
}

int main(void) {
    char b1[17], b2[17];
    for (unsigned n = 0; n < 16; n++) {
        bits(n, 4, b1);
        bits(to_gray(n), 4, b2);
        printf("%2u %s -> %s -> %2u\n", n, b1, b2, from_gray(to_gray(n)));
    }
    int bad = 0, roundtrip_fail = 0;
    for (unsigned n = 0; n < 4096; n++) {
        unsigned d = to_gray(n) ^ to_gray(n + 1);
        if (d == 0 || (d & (d - 1))) bad++;
        if (from_gray(to_gray(n)) != n) roundtrip_fail++;
    }
    printf("single-bit transitions violated: %d, roundtrip failures: %d\n", bad, roundtrip_fail);
    unsigned wrap = to_gray(0) ^ to_gray(4095);
    printf("4096-cycle wrap differs in %d bit(s)\n", __builtin_popcount(wrap));
    return 0;
}
