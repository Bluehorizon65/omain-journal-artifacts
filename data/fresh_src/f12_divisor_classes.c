#include <stdio.h>

/* Classify numbers as deficient, perfect or abundant and find amicable pairs. */
#define LIMIT 10000

static int sigma[LIMIT + 1];

int main(void) {
    for (int i = 1; i <= LIMIT; i++)
        for (int j = 2 * i; j <= LIMIT; j += i) sigma[j] += i;
    int deficient = 0, perfect = 0, abundant = 0;
    printf("perfect:");
    for (int n = 2; n <= LIMIT; n++) {
        if (sigma[n] < n) deficient++;
        else if (sigma[n] == n) { perfect++; printf(" %d", n); }
        else abundant++;
    }
    printf("\ncounts: deficient=%d perfect=%d abundant=%d\n", deficient, perfect, abundant);
    printf("amicable pairs:\n");
    int pairs = 0;
    for (int a = 2; a <= LIMIT; a++) {
        int b = sigma[a];
        if (b > a && b <= LIMIT && sigma[b] == a) {
            printf("  (%d, %d)\n", a, b);
            pairs++;
        }
    }
    int first_odd_abundant = 0;
    for (int n = 1; n <= LIMIT && !first_odd_abundant; n += 2)
        if (sigma[n] > n) first_odd_abundant = n;
    printf("%d pairs; first odd abundant number: %d\n", pairs, first_odd_abundant);
    return 0;
}
