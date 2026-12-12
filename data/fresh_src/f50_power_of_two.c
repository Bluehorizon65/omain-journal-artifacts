#include <stdio.h>
#include <stdint.h>

/* Round up to a power of two, test powers of two, integer log2, and alignment helpers. */
static uint32_t next_pow2(uint32_t v) {
    if (v == 0) return 1;
    v--;
    v |= v >> 1; v |= v >> 2; v |= v >> 4; v |= v >> 8; v |= v >> 16;
    return v + 1;
}

static int is_pow2(uint32_t v) { return v && !(v & (v - 1)); }

static int ilog2(uint32_t v) {
    int r = -1;
    while (v) { v >>= 1; r++; }
    return r;
}

static uint32_t align_up(uint32_t v, uint32_t a) { return (v + a - 1) & ~(a - 1); }

int main(void) {
    uint32_t vals[] = {0, 1, 2, 3, 5, 17, 64, 100, 1000, 4097, 65535, 1u << 30};
    printf("     v  next_pow2 pow2? log2  align16  align4096\n");
    for (int i = 0; i < 12; i++)
        printf("%10u %10u %5s %4d %8u %10u\n", vals[i], next_pow2(vals[i]), is_pow2(vals[i]) ? "yes" : "no",
               ilog2(vals[i]), align_up(vals[i], 16), align_up(vals[i], 4096));
    int pow_count = 0;
    for (uint32_t v = 1; v <= 1000000; v++) pow_count += is_pow2(v);
    printf("powers of two up to 1e6: %d\n", pow_count);
    return 0;
}
