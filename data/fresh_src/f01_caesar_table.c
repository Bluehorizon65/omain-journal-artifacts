#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Rotate letters by k, keep case, leave other characters alone. */
static void rotate(const char *in, char *out, int k) {
    size_t n = strlen(in);
    for (size_t i = 0; i < n; i++) {
        char c = in[i];
        if (isupper((unsigned char)c)) out[i] = (char)('A' + (c - 'A' + k) % 26);
        else if (islower((unsigned char)c)) out[i] = (char)('a' + (c - 'a' + k) % 26);
        else out[i] = c;
    }
    out[n] = '\0';
}

static int letter_sum(const char *s) {
    int total = 0;
    for (; *s; s++)
        if (isalpha((unsigned char)*s)) total += tolower((unsigned char)*s) - 'a' + 1;
    return total;
}

int main(void) {
    const char *msg = "Lanterns glow over the Quiet Harbor at Dusk.";
    char buf[128], back[128];
    int shifts[] = {1, 3, 7, 13, 25};
    for (int i = 0; i < 5; i++) {
        rotate(msg, buf, shifts[i]);
        rotate(buf, back, 26 - shifts[i]);
        printf("k=%2d  %s  sum=%d  roundtrip=%s\n", shifts[i], buf, letter_sum(buf),
               strcmp(back, msg) == 0 ? "ok" : "BROKEN");
    }
    int best = 0, best_sum = -1;
    for (int k = 0; k < 26; k++) {
        rotate(msg, buf, k);
        int s = letter_sum(buf);
        if (s > best_sum) { best_sum = s; best = k; }
    }
    printf("largest letter sum %d at k=%d\n", best_sum, best);
    return 0;
}
