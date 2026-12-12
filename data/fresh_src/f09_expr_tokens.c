#include <stdio.h>
#include <ctype.h>

/* Tokenize and evaluate integer expressions with + - * / and parentheses (recursive descent). */
static const char *p;

static void skip(void) { while (*p == ' ') p++; }
static long expr(void);

static long factor(void) {
    skip();
    if (*p == '(') { p++; long v = expr(); skip(); if (*p == ')') p++; return v; }
    if (*p == '-') { p++; return -factor(); }
    long v = 0;
    while (isdigit((unsigned char)*p)) v = v * 10 + (*p++ - '0');
    return v;
}

static long term(void) {
    long v = factor();
    for (;;) {
        skip();
        if (*p == '*') { p++; v *= factor(); }
        else if (*p == '/') { p++; long d = factor(); v = d ? v / d : 0; }
        else return v;
    }
}

static long expr(void) {
    long v = term();
    for (;;) {
        skip();
        if (*p == '+') { p++; v += term(); }
        else if (*p == '-') { p++; v -= term(); }
        else return v;
    }
}

int main(void) {
    const char *cases[] = {"1 + 2 * 3", "(1 + 2) * 3", "100 / 7 - 3", "-(4 - 10) * 2",
                           "2 * (3 + (4 - 1)) / 3", "42", "8 / 0 + 5"};
    for (int i = 0; i < 7; i++) {
        p = cases[i];
        printf("%-24s = %ld\n", cases[i], expr());
    }
    return 0;
}
