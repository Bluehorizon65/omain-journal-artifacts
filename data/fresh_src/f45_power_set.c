#include <stdio.h>

/* Power set by recursion (include/exclude), listed in order; sizes by cardinality; subsets with even sum. */
static const char *ITEMS[] = {"ink", "pen", "map", "key", "cup"};
static const int PRICE[] = {3, 8, 5, 2, 6};
static int chosen[5], by_size[6], even_sum, printed;

static void gen(int i, int n) {
    if (i == n) {
        int sz = 0, sum = 0;
        for (int k = 0; k < n; k++) if (chosen[k]) { sz++; sum += PRICE[k]; }
        by_size[sz]++;
        if (sum % 2 == 0) even_sum++;
        if (printed < 12) {
            printf("{");
            int first = 1;
            for (int k = 0; k < n; k++)
                if (chosen[k]) { printf(first ? "%s" : ",%s", ITEMS[k]); first = 0; }
            printf("} = %d\n", sum);
            printed++;
        }
        return;
    }
    chosen[i] = 0; gen(i + 1, n);
    chosen[i] = 1; gen(i + 1, n);
    chosen[i] = 0;
}

int main(void) {
    gen(0, 5);
    for (int s = 0; s <= 5; s++) printf("subsets of size %d: %d\n", s, by_size[s]);
    printf("subsets with even total price: %d of 32\n", even_sum);
    int budget = 12, best = 0, best_mask = 0;
    for (int mask = 0; mask < 32; mask++) {
        int sum = 0;
        for (int k = 0; k < 5; k++) if (mask >> k & 1) sum += PRICE[k];
        if (sum <= budget && sum > best) { best = sum; best_mask = mask; }
    }
    printf("best spend within %d: %d (mask %d)\n", budget, best, best_mask);
    return 0;
}
