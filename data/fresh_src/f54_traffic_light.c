#include <stdio.h>

/* Traffic light controller with a pedestrian button and a night mode, driven by a fixed event script. */
enum state { RED, RED_AMBER, GREEN, AMBER, FLASHING };
static const char *NAMES[] = {"RED", "RED+AMBER", "GREEN", "AMBER", "FLASHING"};
static const int DURATION[] = {6, 2, 8, 3, 1};

int main(void) {
    /* events by tick: 'p' pedestrian press, 'n' night on, 'd' day on */
    const char *script = "....p.........p....n.....d..........p.....";
    enum state s = RED;
    int timer = DURATION[RED], ped_wait = 0, changes = 0;
    int time_in[5] = {0};
    for (int t = 0; script[t]; t++) {
        char e = script[t];
        if (e == 'n') { s = FLASHING; timer = 1; changes++; printf("t=%2d night mode\n", t); }
        if (e == 'd' && s == FLASHING) { s = RED; timer = DURATION[RED]; changes++; printf("t=%2d day mode\n", t); }
        if (e == 'p' && s != FLASHING) { ped_wait = 1; printf("t=%2d button pressed during %s\n", t, NAMES[s]); }
        time_in[s]++;
        if (--timer > 0) continue;
        enum state next = s;
        switch (s) {
        case RED: next = RED_AMBER; break;
        case RED_AMBER: next = GREEN; break;
        case GREEN: next = AMBER; break;
        case AMBER: next = RED; if (ped_wait) { printf("t=%2d pedestrians cross\n", t); ped_wait = 0; } break;
        case FLASHING: next = FLASHING; break;
        }
        timer = DURATION[next % 5];
        if (s == GREEN && ped_wait) timer = 1;
        if (next != s) { changes++; printf("t=%2d %s -> %s\n", t, NAMES[s], NAMES[next]); }
        s = next;
    }
    printf("state changes: %d\n", changes);
    for (int k = 0; k < 5; k++) printf("%-9s %d ticks\n", NAMES[k], time_in[k]);
    return 0;
}
