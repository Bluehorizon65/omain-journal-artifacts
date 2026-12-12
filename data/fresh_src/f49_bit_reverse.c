#include <stdio.h>
#include <stdint.h>

/* Reverse bits of 8/16/32-bit words, detect bit palindromes, and rotate. */
static uint32_t rev32(uint32_t x) {
    x = ((x >> 1) & 0x55555555u) | ((x & 0x55555555u) << 1);
    x = ((x >> 2) & 0x33333333u) | ((x & 0x33333333u) << 2);
    x = ((x >> 4) & 0x0F0F0F0Fu) | ((x & 0x0F0F0F0Fu) << 4);
    x = ((x >> 8) & 0x00FF00FFu) | ((x & 0x00FF00FFu) << 8);
    return (x >> 16) | (x << 16);
}

static uint8_t rev8_slow(uint8_t b) {
    uint8_t r = 0;
    for (int i = 0; i < 8; i++) if (b & (1u << i)) r |= (uint8_t)(1u << (7 - i));
    return r;
}

static uint32_t rotl(uint32_t x, int k) { k &= 31; return k ? (x << k) | (x >> (32 - k)) : x; }

int main(void) {
    uint32_t w[] = {1u, 0x80000000u, 0x0000FFFFu, 0x12345678u, 0xF00DCAFEu};
    for (int i = 0; i < 5; i++) printf("rev32(0x%08X) = 0x%08X\n", w[i], rev32(w[i]));
    int agree = 0, pal = 0;
    for (int b = 0; b < 256; b++) {
        uint8_t fast = (uint8_t)(rev32((uint32_t)b) >> 24);
        agree += fast == rev8_slow((uint8_t)b);
        pal += rev8_slow((uint8_t)b) == b;
    }
    printf("8-bit fast/slow agreement: %d/256, bit palindromes: %d\n", agree, pal);
    uint32_t x = 0x0F0000F1u;
    for (int k = 0; k <= 32; k += 8) printf("rotl(0x%08X, %2d) = 0x%08X\n", x, k, rotl(x, k));
    return 0;
}
