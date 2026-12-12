#include <stdio.h>
#include <stdint.h>

/* Three population-count methods must agree; then count set bits across ranges. */
static int pc_loop(uint32_t x) { int c = 0; while (x) { c += x & 1u; x >>= 1; } return c; }
static int pc_kernighan(uint32_t x) { int c = 0; while (x) { x &= x - 1; c++; } return c; }
static int pc_swar(uint32_t x) {
    x = x - ((x >> 1) & 0x55555555u);
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
    x = (x + (x >> 4)) & 0x0F0F0F0Fu;
    return (int)((x * 0x01010101u) >> 24);
}

int main(void) {
    uint32_t samples[] = {0u, 1u, 0xFFu, 0x80000000u, 0xDEADBEEFu, 0x12345678u, 0xFFFFFFFFu, 0xAAAAAAAAu};
    for (int i = 0; i < 8; i++)
        printf("0x%08X: loop=%2d kernighan=%2d swar=%2d\n", samples[i], pc_loop(samples[i]),
               pc_kernighan(samples[i]), pc_swar(samples[i]));
    long total = 0;
    int disagreements = 0, hist[17] = {0};
    for (uint32_t v = 0; v < 65536; v++) {
        int a = pc_loop(v), b = pc_kernighan(v), c = pc_swar(v);
        if (a != b || b != c) disagreements++;
        total += a;
        hist[a]++;
    }
    printf("bits set in 0..65535: %ld, disagreements: %d\n", total, disagreements);
    for (int k = 0; k <= 16; k += 4) printf("values with %2d bits: %d\n", k, hist[k]);
    return 0;
}
