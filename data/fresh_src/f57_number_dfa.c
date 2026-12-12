#include <stdio.h>

/* DFA that accepts decimal numbers: optional sign, digits, optional fraction, optional exponent. */
enum { S_START, S_SIGN, S_INT, S_DOT, S_FRAC, S_LEADDOT, S_EXP, S_EXPSIGN, S_EXPDIG, S_DEAD };

static int cls(char c) {
    if (c >= '0' && c <= '9') return 0;
    if (c == '+' || c == '-') return 1;
    if (c == '.') return 2;
    if (c == 'e' || c == 'E') return 3;
    return 4;
}

/* columns: digit sign dot exp other */
static const int T[10][5] = {
    {S_INT, S_SIGN, S_LEADDOT, S_DEAD, S_DEAD},
    {S_INT, S_DEAD, S_LEADDOT, S_DEAD, S_DEAD},
    {S_INT, S_DEAD, S_DOT, S_EXP, S_DEAD},
    {S_FRAC, S_DEAD, S_DEAD, S_EXP, S_DEAD},
    {S_FRAC, S_DEAD, S_DEAD, S_EXP, S_DEAD},
    {S_FRAC, S_DEAD, S_DEAD, S_DEAD, S_DEAD},
    {S_EXPDIG, S_EXPSIGN, S_DEAD, S_DEAD, S_DEAD},
    {S_EXPDIG, S_DEAD, S_DEAD, S_DEAD, S_DEAD},
    {S_EXPDIG, S_DEAD, S_DEAD, S_DEAD, S_DEAD},
    {S_DEAD, S_DEAD, S_DEAD, S_DEAD, S_DEAD},
};

static int accept(const char *s, int *steps) {
    int st = S_START;
    *steps = 0;
    for (; *s && st != S_DEAD; s++, (*steps)++) st = T[st][cls(*s)];
    return st == S_INT || st == S_DOT || st == S_FRAC || st == S_EXPDIG;
}

int main(void) {
    const char *in[] = {"0", "-17", "+3.25", "6.", ".5", "1e9", "2.5E-3", "-.", "e5", "1e", "12a", "--4", "3.1.4", "+.8e+12", ""};
    int acc = 0;
    for (int i = 0; i < 15; i++) {
        int steps, ok = accept(in[i], &steps);
        acc += ok;
        printf("%-10s %-6s (%d steps)\n", in[i][0] ? in[i] : "<empty>", ok ? "number" : "reject", steps);
    }
    printf("accepted %d of 15\n", acc);
    return 0;
}
