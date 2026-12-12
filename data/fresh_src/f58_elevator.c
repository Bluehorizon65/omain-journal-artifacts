#include <stdio.h>

/* Single elevator with the SCAN policy serving a fixed list of timed requests. */
#define FLOORS 10
struct req { int at_tick, floor; };

int main(void) {
    struct req reqs[] = {{0, 7}, {1, 3}, {2, 9}, {4, 1}, {6, 5}, {9, 0}, {10, 8}, {15, 2}, {16, 6}, {22, 4}};
    int nreq = 10, next_req = 0;
    int pending[FLOORS] = {0};
    int floor = 0, dir = 1, served = 0, travelled = 0, waiting_total = 0;
    int requested_at[FLOORS];
    for (int t = 0; t < 80 && served < nreq; t++) {
        while (next_req < nreq && reqs[next_req].at_tick == t) {
            int f = reqs[next_req].floor;
            if (!pending[f]) requested_at[f] = t;
            pending[f]++;
            next_req++;
        }
        if (pending[floor]) {
            waiting_total += (t - requested_at[floor]) * pending[floor];
            served += pending[floor];
            printf("t=%2d stop at %d (%d request%s)\n", t, floor, pending[floor], pending[floor] > 1 ? "s" : "");
            pending[floor] = 0;
            continue;
        }
        int ahead = 0, behind = 0;
        for (int f = 0; f < FLOORS; f++) {
            if (!pending[f]) continue;
            if ((f - floor) * dir > 0) ahead = 1; else behind = 1;
        }
        if (!ahead && behind) dir = -dir;
        if (ahead || behind) { floor += dir; travelled++; }
    }
    printf("served %d requests, travelled %d floors, mean wait %.2f ticks\n", served, travelled,
           served ? (double)waiting_total / served : 0.0);
    return 0;
}
