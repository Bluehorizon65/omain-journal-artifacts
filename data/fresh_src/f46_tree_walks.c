#include <stdio.h>

/* Binary search tree in arrays: insert, three recursive traversals, height, and range sum. */
#define MAXN 32
static int key[MAXN], left_[MAXN], right_[MAXN], used;

static int insert(int root, int k) {
    if (root < 0) { key[used] = k; left_[used] = right_[used] = -1; return used++; }
    if (k < key[root]) left_[root] = insert(left_[root], k);
    else right_[root] = insert(right_[root], k);
    return root;
}

static void pre(int t) { if (t < 0) return; printf(" %d", key[t]); pre(left_[t]); pre(right_[t]); }
static void in(int t) { if (t < 0) return; in(left_[t]); printf(" %d", key[t]); in(right_[t]); }
static void post(int t) { if (t < 0) return; post(left_[t]); post(right_[t]); printf(" %d", key[t]); }

static int height(int t) {
    if (t < 0) return 0;
    int a = height(left_[t]), b = height(right_[t]);
    return 1 + (a > b ? a : b);
}

static int range_sum(int t, int lo, int hi) {
    if (t < 0) return 0;
    if (key[t] < lo) return range_sum(right_[t], lo, hi);
    if (key[t] > hi) return range_sum(left_[t], lo, hi);
    return key[t] + range_sum(left_[t], lo, hi) + range_sum(right_[t], lo, hi);
}

int main(void) {
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65, 10, 75};
    int root = -1;
    for (int i = 0; i < 12; i++) root = insert(root, keys[i]);
    printf("pre: "); pre(root); printf("\n");
    printf("in:  "); in(root); printf("\n");
    printf("post:"); post(root); printf("\n");
    printf("height %d, nodes %d\n", height(root), used);
    printf("sum in [33, 66] = %d\n", range_sum(root, 33, 66));
    return 0;
}
