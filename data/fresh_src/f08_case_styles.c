#include <stdio.h>
#include <ctype.h>
#include <string.h>

/* Convert a phrase to Title Case, snake_case and camelCase. */
static void title(const char *s, char *o) {
    int start = 1;
    for (; *s; s++, o++) {
        *o = start ? (char)toupper((unsigned char)*s) : (char)tolower((unsigned char)*s);
        start = (*s == ' ');
    }
    *o = '\0';
}

static void snake(const char *s, char *o) {
    for (; *s; s++, o++) *o = (*s == ' ') ? '_' : (char)tolower((unsigned char)*s);
    *o = '\0';
}

static void camel(const char *s, char *o) {
    int up = 0, first = 1;
    for (; *s; s++) {
        if (*s == ' ') { up = 1; continue; }
        if (first) { *o++ = (char)tolower((unsigned char)*s); first = 0; }
        else *o++ = up ? (char)toupper((unsigned char)*s) : (char)tolower((unsigned char)*s);
        up = 0;
    }
    *o = '\0';
}

int main(void) {
    const char *phrases[] = {"parse config file", "MAX buffer SIZE", "open the gate", "x"};
    char a[64], b[64], c[64];
    for (int i = 0; i < 4; i++) {
        title(phrases[i], a);
        snake(phrases[i], b);
        camel(phrases[i], c);
        printf("[%s]\n  title: %s\n  snake: %s\n  camel: %s (len %zu)\n", phrases[i], a, b, c, strlen(c));
    }
    return 0;
}
