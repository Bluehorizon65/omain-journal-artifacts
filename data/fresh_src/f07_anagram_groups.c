#include <stdio.h>
#include <string.h>

#define N 12

static void signature(const char *w, char *sig) {
    int cnt[26] = {0};
    for (; *w; w++) cnt[*w - 'a']++;
    int o = 0;
    for (int k = 0; k < 26; k++)
        while (cnt[k]--) sig[o++] = (char)('a' + k);
    sig[o] = '\0';
}

int main(void) {
    const char *words[N] = {"listen", "silent", "enlist", "stone", "notes", "onset",
                            "tones", "apple", "parsec", "scrape", "spacer", "lemon"};
    char sigs[N][16];
    int group[N];
    for (int i = 0; i < N; i++) { signature(words[i], sigs[i]); group[i] = -1; }
    int groups = 0;
    for (int i = 0; i < N; i++) {
        if (group[i] != -1) continue;
        group[i] = groups;
        for (int j = i + 1; j < N; j++)
            if (group[j] == -1 && strcmp(sigs[i], sigs[j]) == 0) group[j] = groups;
        groups++;
    }
    for (int g = 0; g < groups; g++) {
        int size = 0;
        for (int i = 0; i < N; i++) size += group[i] == g;
        printf("group %d (%d):", g, size);
        for (int i = 0; i < N; i++)
            if (group[i] == g) printf(" %s", words[i]);
        printf("\n");
    }
    printf("%d words in %d groups\n", N, groups);
    return 0;
}
