#include <stdio.h>
#include <stdint.h>

/* Parity, Hamming distance, and a Hamming(7,4) encoder/decoder that corrects single-bit errors. */
static int parity(uint32_t x) { x ^= x >> 16; x ^= x >> 8; x ^= x >> 4; x ^= x >> 2; x ^= x >> 1; return (int)(x & 1u); }
static int dist(uint32_t a, uint32_t b) { return __builtin_popcount(a ^ b); }

static uint8_t encode(uint8_t d) {
    int d1 = d & 1, d2 = d >> 1 & 1, d3 = d >> 2 & 1, d4 = d >> 3 & 1;
    int p1 = d1 ^ d2 ^ d4, p2 = d1 ^ d3 ^ d4, p3 = d2 ^ d3 ^ d4;
    /* bit positions 1..7: p1 p2 d1 p3 d2 d3 d4 */
    return (uint8_t)(p1 | p2 << 1 | d1 << 2 | p3 << 3 | d2 << 4 | d3 << 5 | d4 << 6);
}

static uint8_t decode(uint8_t c, int *fixed) {
    int s = 0;
    for (int pos = 1; pos <= 7; pos++) if (c >> (pos - 1) & 1) s ^= pos;
    *fixed = s;
    if (s) c ^= (uint8_t)(1u << (s - 1));
    return (uint8_t)((c >> 2 & 1) | (c >> 4 & 1) << 1 | (c >> 5 & 1) << 2 | (c >> 6 & 1) << 3);
}

int main(void) {
    uint32_t w[] = {0u, 7u, 0x80000001u, 0xFFFFFFFEu};
    for (int i = 0; i < 4; i++) printf("parity(0x%08X)=%d\n", w[i], parity(w[i]));
    printf("dist(0xF0F0, 0x0FF0)=%d dist(1,2)=%d\n", dist(0xF0F0u, 0x0FF0u), dist(1u, 2u));
    int corrected = 0, total = 0;
    for (uint8_t d = 0; d < 16; d++) {
        uint8_t c = encode(d);
        for (int flip = -1; flip < 7; flip++) {
            uint8_t r = flip < 0 ? c : (uint8_t)(c ^ (1u << flip));
            int fixed;
            corrected += decode(r, &fixed) == d;
            total++;
        }
    }
    printf("hamming(7,4): %d/%d words decoded correctly (0 or 1 flipped bit)\n", corrected, total);
    int min_d = 99;
    for (int a = 0; a < 16; a++)
        for (int b = a + 1; b < 16; b++) { int t = dist(encode((uint8_t)a), encode((uint8_t)b)); if (t < min_d) min_d = t; }
    printf("minimum codeword distance: %d\n", min_d);
    return 0;
}
