#include <stdio.h>

/* Accounts in cents, transfers with overdraft limits, monthly interest, audit of the total. */
struct account { int id; long cents; long overdraft; };
struct transfer { int from, to; long cents; };

static struct account acc[] = {{101, 250000, 0}, {102, 4000, 50000}, {103, 99000, 0}, {104, 0, 10000}};

static struct account *get(int id) {
    for (int i = 0; i < 4; i++) if (acc[i].id == id) return &acc[i];
    return 0;
}

int main(void) {
    long before = 0;
    for (int i = 0; i < 4; i++) before += acc[i].cents;
    struct transfer t[] = {{101, 102, 75000}, {102, 104, 120000}, {103, 101, 5000},
                           {104, 103, 9000}, {104, 103, 5000}, {102, 999, 100}};
    for (int i = 0; i < 6; i++) {
        struct account *a = get(t[i].from), *b = get(t[i].to);
        const char *status = "ok";
        if (!a || !b) status = "no such account";
        else if (a->cents - t[i].cents < -a->overdraft) status = "declined";
        else { a->cents -= t[i].cents; b->cents += t[i].cents; }
        printf("%d -> %d %8.2f : %s\n", t[i].from, t[i].to, t[i].cents / 100.0, status);
    }
    long after = 0;
    for (int i = 0; i < 4; i++) after += acc[i].cents;
    printf("money conserved: %s\n", before == after ? "yes" : "no");
    for (int i = 0; i < 4; i++) {
        long interest = acc[i].cents > 0 ? acc[i].cents * 15 / 1000 : acc[i].cents * 90 / 1000;
        acc[i].cents += interest;
        printf("acct %d balance %10.2f (interest %+.2f)\n", acc[i].id, acc[i].cents / 100.0, interest / 100.0);
    }
    return 0;
}
