#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXW 64

struct entry { char word[24]; int count; };

static const char *TEXT =
    "the river bends where the old mill stands and the mill wheel turns "
    "slowly while the river carries leaves past the stones and the stones "
    "remember every flood that the river ever brought to the mill";

int main(void) {
    struct entry table[MAXW];
    int used = 0;
    char w[24];
    int len = 0;
    for (const char *p = TEXT;; p++) {
        if (isalpha((unsigned char)*p) && len < 23) {
            w[len++] = *p;
            continue;
        }
        if (len > 0) {
            w[len] = '\0';
            int k = 0;
            while (k < used && strcmp(table[k].word, w) != 0) k++;
            if (k == used && used < MAXW) { strcpy(table[used].word, w); table[used].count = 0; used++; }
            if (k < used) table[k].count++;
            len = 0;
        }
        if (*p == '\0') break;
    }
    /* sort by count desc, then word asc */
    for (int i = 1; i < used; i++) {
        struct entry t = table[i];
        int j = i - 1;
        while (j >= 0 && (table[j].count < t.count ||
               (table[j].count == t.count && strcmp(table[j].word, t.word) > 0))) {
            table[j + 1] = table[j];
            j--;
        }
        table[j + 1] = t;
    }
    printf("distinct words: %d\n", used);
    for (int i = 0; i < used && i < 8; i++)
        printf("%2d. %-10s %d\n", i + 1, table[i].word, table[i].count);
    return 0;
}
