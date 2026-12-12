#include <stdio.h>
#include <string.h>

/* Longest palindromic substring by centre expansion, plus palindrome count. */
static int expand(const char *s, int n, int l, int r) {
    while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
    return r - l - 1;
}

static void longest(const char *s, int *start, int *len) {
    int n = (int)strlen(s);
    *start = 0; *len = n ? 1 : 0;
    for (int c = 0; c < n; c++) {
        int a = expand(s, n, c, c), b = expand(s, n, c, c + 1);
        int m = a > b ? a : b;
        if (m > *len) { *len = m; *start = c - (m - 1) / 2; }
    }
}

static int count_pals(const char *s) {
    int n = (int)strlen(s), total = 0;
    for (int c = 0; c < n; c++) {
        for (int l = c, r = c; l >= 0 && r < n && s[l] == s[r]; l--, r++) total++;
        for (int l = c, r = c + 1; l >= 0 && r < n && s[l] == s[r]; l--, r++) total++;
    }
    return total;
}

int main(void) {
    const char *words[] = {"bananas", "forgeeksskeegfor", "abacdfgdcaba", "cbbd", "noonracecar", "xyz"};
    for (int i = 0; i < 6; i++) {
        int st, ln;
        longest(words[i], &st, &ln);
        printf("%-18s longest=\"%.*s\" (len %d) palindromic substrings=%d\n",
               words[i], ln, words[i] + st, ln, count_pals(words[i]));
    }
    return 0;
}
