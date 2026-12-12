#include <stdio.h>
#include <string.h>

/* A small warehouse ledger: receipts, shipments, reorder alerts and stock value. */
struct item { char sku[8]; int qty; int reorder_at; double unit_cost; };
struct move { char sku[8]; int delta; };

static struct item stock[] = {
    {"BOLT", 500, 200, 0.12}, {"NUT", 800, 300, 0.05}, {"GEAR", 40, 25, 7.50},
    {"BELT", 18, 10, 12.25}, {"PUMP", 6, 4, 145.00},
};
static const int NS = 5;

static struct item *find(const char *sku) {
    for (int i = 0; i < NS; i++)
        if (strcmp(stock[i].sku, sku) == 0) return &stock[i];
    return NULL;
}

int main(void) {
    struct move log[] = {
        {"BOLT", -340}, {"GEAR", -20}, {"NUT", +1000}, {"PUMP", -3}, {"BELT", -9},
        {"AXLE", +5}, {"GEAR", +30}, {"BOLT", -200}, {"PUMP", -2},
    };
    int rejected = 0;
    for (int i = 0; i < 9; i++) {
        struct item *it = find(log[i].sku);
        if (!it) { printf("unknown sku %s\n", log[i].sku); rejected++; continue; }
        if (it->qty + log[i].delta < 0) { printf("refused %s %+d (only %d)\n", it->sku, log[i].delta, it->qty); rejected++; continue; }
        it->qty += log[i].delta;
    }
    double value = 0;
    for (int i = 0; i < NS; i++) {
        value += stock[i].qty * stock[i].unit_cost;
        printf("%-5s qty=%5d %s\n", stock[i].sku, stock[i].qty, stock[i].qty <= stock[i].reorder_at ? "REORDER" : "");
    }
    printf("stock value %.2f, rejected moves %d\n", value, rejected);
    return 0;
}
