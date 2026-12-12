#include <stdio.h>
#include <string.h>

static const int VAL[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
static const char *SYM[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};

static void to_roman(int n, char *out) {
    out[0] = '\0';
    for (int i = 0; i < 13; i++)
        while (n >= VAL[i]) { strcat(out, SYM[i]); n -= VAL[i]; }
}

static int digit(char c) {
    switch (c) {
    case 'I': return 1; case 'V': return 5; case 'X': return 10; case 'L': return 50;
    case 'C': return 100; case 'D': return 500; case 'M': return 1000;
    default: return 0;
    }
}

static int from_roman(const char *s) {
    int total = 0;
    for (int i = 0; s[i]; i++) {
        int a = digit(s[i]), b = digit(s[i + 1]);
        total += (a < b) ? -a : a;
    }
    return total;
}

int main(void) {
    int nums[] = {4, 9, 14, 40, 99, 444, 1994, 2024, 3888, 3999};
    char r[32];
    int longest = 0, which = 0;
    for (int i = 0; i < 10; i++) {
        to_roman(nums[i], r);
        int back = from_roman(r);
        if ((int)strlen(r) > longest) { longest = (int)strlen(r); which = nums[i]; }
        printf("%5d = %-16s -> %5d %s\n", nums[i], r, back, back == nums[i] ? "" : "ERR");
    }
    printf("longest numeral: %d (%d symbols)\n", which, longest);
    return 0;
}
