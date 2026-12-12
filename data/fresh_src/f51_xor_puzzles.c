#include <stdio.h>

/* XOR tricks: find the missing number, the single unpaired element, two unpaired elements, swap without temp. */
int main(void) {
    int seq[] = {1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 12};
    int n = 12, x = 0;
    for (int i = 1; i <= n; i++) x ^= i;
    for (int i = 0; i < n - 1; i++) x ^= seq[i];
    printf("missing from 1..%d: %d\n", n, x);

    int pairs[] = {14, 3, 9, 14, 21, 3, 9, 7, 21};
    int single = 0;
    for (int i = 0; i < 9; i++) single ^= pairs[i];
    printf("unpaired element: %d\n", single);

    int two[] = {40, 11, 7, 40, 13, 7, 99, 13};
    int all = 0;
    for (int i = 0; i < 8; i++) all ^= two[i];
    int low = all & -all, a = 0, b = 0;
    for (int i = 0; i < 8; i++) {
        if (two[i] & low) a ^= two[i];
        else b ^= two[i];
    }
    printf("two unpaired elements: %d and %d\n", a < b ? a : b, a < b ? b : a);

    int p = 1234, q = -987;
    p ^= q; q ^= p; p ^= q;
    printf("after xor swap: p=%d q=%d\n", p, q);

    unsigned key = 0x5Au, msg[] = {'B', 'r', 'a', 'v', 'o'};
    printf("xor cipher:");
    for (int i = 0; i < 5; i++) printf(" %02X", msg[i] ^ key);
    printf(" ->");
    for (int i = 0; i < 5; i++) printf("%c", (char)((msg[i] ^ key) ^ key));
    printf("\n");
    unsigned prefix[9] = {0};
    for (int i = 0; i < 8; i++) prefix[i + 1] = prefix[i] ^ (unsigned)two[i];
    printf("xor of two[2..5] = %u\n", prefix[6] ^ prefix[2]);
    return 0;
}
