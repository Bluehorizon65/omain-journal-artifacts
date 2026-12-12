#include <stdio.h>

/* Character-level state machine that strips C comments while respecting string and char literals. */
enum mode { CODE, SLASH, LINE_C, BLOCK_C, BLOCK_STAR, STR, STR_ESC, CHR, CHR_ESC };

static const char *SRC =
    "int x = 1; // set x\n"
    "char *s = \"not // a comment\";\n"
    "/* block\n   comment */ int y = 2;\n"
    "char c = '/'; int z = x / y; /* tail */\n"
    "char q = '\\''; char *t = \"esc \\\" /* still string */\";\n";

int main(void) {
    enum mode m = CODE;
    int removed = 0, kept = 0;
    for (const char *p = SRC; *p; p++) {
        char c = *p;
        switch (m) {
        case CODE:
            if (c == '/') m = SLASH;
            else { putchar(c); kept++; if (c == '"') m = STR; else if (c == '\'') m = CHR; }
            break;
        case SLASH:
            if (c == '/') { m = LINE_C; removed += 2; }
            else if (c == '*') { m = BLOCK_C; removed += 2; }
            else { putchar('/'); putchar(c); kept += 2; m = c == '"' ? STR : CODE; }
            break;
        case LINE_C: if (c == '\n') { putchar('\n'); m = CODE; } else removed++; break;
        case BLOCK_C: removed++; if (c == '*') m = BLOCK_STAR; break;
        case BLOCK_STAR: removed++; if (c == '/') { m = CODE; putchar(' '); } else if (c != '*') m = BLOCK_C; break;
        case STR: putchar(c); kept++; if (c == '\\') m = STR_ESC; else if (c == '"') m = CODE; break;
        case STR_ESC: putchar(c); kept++; m = STR; break;
        case CHR: putchar(c); kept++; if (c == '\\') m = CHR_ESC; else if (c == '\'') m = CODE; break;
        case CHR_ESC: putchar(c); kept++; m = CHR; break;
        }
    }
    printf("--\nkept %d chars, removed %d comment chars\n", kept, removed);
    return 0;
}
