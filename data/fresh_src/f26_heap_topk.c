#include <stdio.h>

/* Keep the top-K largest values of a stream with a min-heap. */
#define K 6

static int heap[K], size;

static void sift_down(int i) {
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < size && heap[l] < heap[m]) m = l;
        if (r < size && heap[r] < heap[m]) m = r;
        if (m == i) return;
        int t = heap[i]; heap[i] = heap[m]; heap[m] = t; i = m;
    }
}

static void sift_up(int i) {
    while (i > 0 && heap[(i - 1) / 2] > heap[i]) {
        int p = (i - 1) / 2, t = heap[i]; heap[i] = heap[p]; heap[p] = t; i = p;
    }
}

static void offer(int v) {
    if (size < K) { heap[size++] = v; sift_up(size - 1); }
    else if (v > heap[0]) { heap[0] = v; sift_down(0); }
}

int main(void) {
    unsigned x = 777;
    int seen = 0;
    for (int i = 0; i < 500; i++) {
        x = x * 1664525u + 1013904223u;
        offer((int)(x % 100000));
        seen++;
        if (seen % 100 == 0) printf("after %3d values the K-th largest is %d\n", seen, heap[0]);
    }
    int out[K], n = size;
    for (int i = n - 1; i >= 0; i--) {
        out[i] = heap[0];
        heap[0] = heap[--size];
        sift_down(0);
    }
    printf("top %d (descending):", K);
    for (int i = n - 1; i >= 0; i--) printf(" %d", out[i]);
    printf("\n");
    return 0;
}
