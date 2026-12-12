#include <stdio.h>

/* Vending machine: coins, selections, change with the fewest coins from a limited coin store. */
enum st { IDLE, COLLECTING, VENDING };
struct product { const char *name; int price; int left; };

static int coin_vals[] = {100, 50, 20, 10, 5};
static int coin_stock[] = {2, 3, 4, 5, 6};

static int give_change(int amount) {
    int coins = 0;
    for (int i = 0; i < 5; i++)
        while (amount >= coin_vals[i] && coin_stock[i] > 0) { amount -= coin_vals[i]; coin_stock[i]--; coins++; }
    return amount == 0 ? coins : -1;
}

int main(void) {
    struct product menu[] = {{"water", 65, 2}, {"juice", 120, 1}, {"chips", 85, 3}};
    /* actions: positive = coin inserted, negative = select product -(index+1), 0 = cancel */
    int actions[] = {50, 20, -1, 100, 20, -2, 100, 0, 50, 50, -2, 100, -3, 20, 20, 50, -1, -1};
    enum st s = IDLE;
    int credit = 0, sales = 0, revenue = 0;
    for (int i = 0; i < 18; i++) {
        int a = actions[i];
        if (a > 0) { credit += a; s = COLLECTING; printf("coin %3d credit %3d\n", a, credit); continue; }
        if (a == 0) { printf("cancel: return %d\n", credit); credit = 0; s = IDLE; continue; }
        struct product *p = &menu[-a - 1];
        if (p->left == 0) { printf("%s sold out\n", p->name); continue; }
        if (credit < p->price) { printf("%s costs %d, credit %d\n", p->name, p->price, credit); continue; }
        s = VENDING;
        int change = credit - p->price, coins = give_change(change);
        p->left--; sales++; revenue += p->price;
        printf("vend %s, change %d in %d coin(s)%s\n", p->name, change, coins < 0 ? 0 : coins, coins < 0 ? " [EXACT CHANGE FAILED]" : "");
        credit = 0; s = IDLE;
    }
    printf("final state %s, sales %d, revenue %d\n", s == IDLE ? "IDLE" : "BUSY", sales, revenue);
    return 0;
}
