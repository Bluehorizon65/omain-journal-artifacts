#include <stdio.h>

/* Singly linked list on a static node pool: insert sorted, delete, reverse, merge. */
#define POOL 32
struct node { int v; int next; };
static struct node pool[POOL];
static int free_head;

static void pool_init(void) {
    for (int i = 0; i < POOL - 1; i++) pool[i].next = i + 1;
    pool[POOL - 1].next = -1;
    free_head = 0;
}
static int alloc(int v) { int i = free_head; free_head = pool[i].next; pool[i].v = v; pool[i].next = -1; return i; }
static void release(int i) { pool[i].next = free_head; free_head = i; }

static int insert_sorted(int head, int v) {
    int n = alloc(v);
    if (head < 0 || pool[head].v >= v) { pool[n].next = head; return n; }
    int c = head;
    while (pool[c].next >= 0 && pool[pool[c].next].v < v) c = pool[c].next;
    pool[n].next = pool[c].next; pool[c].next = n;
    return head;
}

static int remove_value(int head, int v) {
    int prev = -1, c = head;
    while (c >= 0 && pool[c].v != v) { prev = c; c = pool[c].next; }
    if (c < 0) return head;
    if (prev < 0) head = pool[c].next; else pool[prev].next = pool[c].next;
    release(c);
    return head;
}

static int reverse(int head) {
    int prev = -1;
    while (head >= 0) { int nx = pool[head].next; pool[head].next = prev; prev = head; head = nx; }
    return prev;
}

static void print(const char *label, int h) {
    printf("%-9s", label);
    for (; h >= 0; h = pool[h].next) printf(" %d", pool[h].v);
    printf("\n");
}

int main(void) {
    pool_init();
    int a = -1, b = -1;
    int va[] = {42, 7, 19, 88, 3, 56}, vb[] = {10, 64, 1, 33};
    for (int i = 0; i < 6; i++) a = insert_sorted(a, va[i]);
    for (int i = 0; i < 4; i++) b = insert_sorted(b, vb[i]);
    print("a", a); print("b", b);
    a = remove_value(a, 19); a = remove_value(a, 3); a = remove_value(a, 999);
    print("a-19-3", a);
    int m = -1;
    for (int h = a; h >= 0; h = pool[h].next) m = insert_sorted(m, pool[h].v);
    for (int h = b; h >= 0; h = pool[h].next) m = insert_sorted(m, pool[h].v);
    print("merged", m);
    print("reversed", reverse(m));
    return 0;
}
