#include <stdio.h>

/* Coin-operated turnstile with fraud detection: pushes while locked raise an alarm after three tries. */
enum st { LOCKED, UNLOCKED, ALARM };
static const char *NAME[] = {"LOCKED", "UNLOCKED", "ALARM"};

int main(void) {
    /* c = coin, p = push, r = reset by staff */
    const char *events = "cpcpppcppppcrcpccpp";
    enum st s = LOCKED;
    int passed = 0, coins = 0, refunds = 0, bad_pushes = 0, alarms = 0;
    int counts[3][3] = {{0}};
    for (int i = 0; events[i]; i++) {
        char e = events[i];
        enum st prev = s;
        switch (s) {
        case LOCKED:
            if (e == 'c') { s = UNLOCKED; coins++; }
            else if (e == 'p') { if (++bad_pushes >= 3) { s = ALARM; alarms++; } }
            break;
        case UNLOCKED:
            if (e == 'p') { s = LOCKED; passed++; bad_pushes = 0; }
            else if (e == 'c') { refunds++; }
            break;
        case ALARM:
            if (e == 'r') { s = LOCKED; bad_pushes = 0; }
            else if (e == 'c') refunds++;
            break;
        }
        counts[prev][s]++;
        printf("%2d %c %-8s -> %s\n", i, e, NAME[prev], NAME[s]);
    }
    printf("passed=%d coins=%d refunds=%d alarms=%d\n", passed, coins, refunds, alarms);
    printf("transition matrix (from rows):\n");
    for (int a = 0; a < 3; a++) printf("  %-8s %d %d %d\n", NAME[a], counts[a][0], counts[a][1], counts[a][2]);
    return 0;
}
