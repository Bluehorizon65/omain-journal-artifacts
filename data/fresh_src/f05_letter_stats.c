#include <stdio.h>
#include <ctype.h>

static const char *LINES[] = {
    "Copper kettles whistle in the early morning.",
    "Seven quiet owls watched the frozen orchard.",
    "Rhythm myths fly by in crypts.",
    "An eagle soared above amber valleys.",
};

static int is_vowel(int c) {
    c = tolower(c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

int main(void) {
    int hist[26] = {0};
    int grand_v = 0, grand_c = 0;
    for (int i = 0; i < 4; i++) {
        int v = 0, c = 0, spaces = 0, other = 0;
        for (const char *p = LINES[i]; *p; p++) {
            unsigned char ch = (unsigned char)*p;
            if (isalpha(ch)) {
                hist[tolower(ch) - 'a']++;
                if (is_vowel(ch)) v++; else c++;
            } else if (ch == ' ') spaces++;
            else other++;
        }
        grand_v += v; grand_c += c;
        printf("line %d: vowels=%2d consonants=%2d spaces=%d other=%d\n", i + 1, v, c, spaces, other);
    }
    printf("total vowels=%d consonants=%d\n", grand_v, grand_c);
    printf("letters never used:");
    for (int k = 0; k < 26; k++)
        if (!hist[k]) printf(" %c", 'a' + k);
    printf("\nmost common letter: ");
    int best = 0;
    for (int k = 1; k < 26; k++)
        if (hist[k] > hist[best]) best = k;
    printf("%c (%d)\n", 'a' + best, hist[best]);
    return 0;
}
