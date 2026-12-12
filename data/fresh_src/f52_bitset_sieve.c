#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* Odd-only bitset sieve of Eratosthenes; compare with a byte sieve and report memory used. */
#define LIM 1000000

static uint64_t bits[(LIM / 2) / 64 + 1];
static unsigned char bytes[LIM + 1];

static int get(long i) { return (int)(bits[i >> 6] >> (i & 63) & 1u); }
static void set(long i) { bits[i >> 6] |= (uint64_t)1 << (i & 63); }

int main(void) {
    /* bit k represents the odd number 2k+1; a set bit means composite */
    for (long k = 1; (2 * k + 1) * (2 * k + 1) <= LIM; k++)
        if (!get(k))
            for (long m = (2 * k + 1) * (2 * k + 1); m <= LIM; m += 2 * (2 * k + 1)) set(m / 2);
    long count = 1;
    for (long k = 1; 2 * k + 1 <= LIM; k++) count += !get(k);
    memset(bytes, 1, sizeof bytes);
    bytes[0] = bytes[1] = 0;
    for (long i = 2; i * i <= LIM; i++)
        if (bytes[i]) for (long j = i * i; j <= LIM; j += i) bytes[j] = 0;
    long count2 = 0;
    for (long i = 0; i <= LIM; i++) count2 += bytes[i];
    printf("primes <= %d: bitset %ld, byte sieve %ld\n", LIM, count, count2);
    printf("memory: bitset %zu bytes vs byte sieve %zu bytes\n", sizeof bits, sizeof bytes);
    printf("largest five:");
    int shown = 0;
    for (long k = (LIM - 1) / 2; k >= 1 && shown < 5; k--)
        if (!get(k)) { printf(" %ld", 2 * k + 1); shown++; }
    printf("\n");
    return 0;
}
