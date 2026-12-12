#include <stdio.h>
#include <string.h>

/* Run-length encode as <count><char>, then decode and compare. */
static int encode(const char *s, char *out) {
    int o = 0;
    for (int i = 0; s[i];) {
        int j = i;
        while (s[j] == s[i] && j - i < 9) j++;
        out[o++] = (char)('0' + (j - i));
        out[o++] = s[i];
        i = j;
    }
    out[o] = '\0';
    return o;
}

static int decode(const char *s, char *out) {
    int o = 0;
    for (int i = 0; s[i] && s[i + 1]; i += 2)
        for (int r = 0; r < s[i] - '0'; r++) out[o++] = s[i + 1];
    out[o] = '\0';
    return o;
}

int main(void) {
    const char *samples[] = {
        "aaabccddddde",
        "zzzzzzzzzzzzzzyx",
        "abcdef",
        "mmmmnnnnoooopppp",
        "q",
    };
    char enc[128], dec[128];
    int total_in = 0, total_out = 0;
    for (int i = 0; i < 5; i++) {
        int n = (int)strlen(samples[i]);
        int e = encode(samples[i], enc);
        decode(enc, dec);
        total_in += n;
        total_out += e;
        printf("%-18s -> %-24s (%2d -> %2d) %s\n", samples[i], enc, n, e,
               strcmp(dec, samples[i]) == 0 ? "lossless" : "MISMATCH");
    }
    printf("overall ratio %d/%d = %.3f\n", total_out, total_in, (double)total_out / total_in);
    return 0;
}
