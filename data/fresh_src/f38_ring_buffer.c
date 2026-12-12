#include <stdio.h>

/* Fixed-capacity ring buffer queue with overwrite-oldest policy and a moving average. */
#define CAP 5
struct ring { int buf[CAP]; int head, count; long dropped; };

static void push(struct ring *r, int v) {
    if (r->count == CAP) { r->head = (r->head + 1) % CAP; r->count--; r->dropped++; }
    r->buf[(r->head + r->count) % CAP] = v;
    r->count++;
}

static int pop(struct ring *r, int *out) {
    if (!r->count) return 0;
    *out = r->buf[r->head];
    r->head = (r->head + 1) % CAP;
    r->count--;
    return 1;
}

static double average(const struct ring *r) {
    long s = 0;
    for (int i = 0; i < r->count; i++) s += r->buf[(r->head + i) % CAP];
    return r->count ? (double)s / r->count : 0.0;
}

int main(void) {
    struct ring r = {{0}, 0, 0, 0};
    int readings[] = {12, 15, 11, 30, 28, 26, 9, 14, 40, 41, 39, 38};
    for (int i = 0; i < 12; i++) {
        push(&r, readings[i]);
        printf("in %2d  window avg %6.2f  size %d\n", readings[i], average(&r), r.count);
        if (i == 7) {
            int v = 0;
            pop(&r, &v); printf("popped %d\n", v);
            pop(&r, &v); printf("popped %d\n", v);
        }
    }
    printf("dropped %ld oldest values\ndrain:", r.dropped);
    int v = 0;
    while (pop(&r, &v)) printf(" %d", v);
    printf("\n");
    return 0;
}
