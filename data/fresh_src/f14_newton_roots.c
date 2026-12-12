#include <stdio.h>
#include <math.h>

/* Newton iteration for square and cube roots with iteration counts. */
static double nsqrt(double a, int *iters) {
    double x = a > 1 ? a : 1;
    *iters = 0;
    for (;;) {
        double nx = 0.5 * (x + a / x);
        (*iters)++;
        if (fabs(nx - x) < 1e-12 || *iters > 100) return nx;
        x = nx;
    }
}

static double ncbrt(double a, int *iters) {
    double x = a > 1 ? a : 1;
    *iters = 0;
    for (;;) {
        double nx = (2 * x + a / (x * x)) / 3;
        (*iters)++;
        if (fabs(nx - x) < 1e-12 || *iters > 100) return nx;
        x = nx;
    }
}

int main(void) {
    double vals[] = {2, 10, 144, 1000, 12345.678, 0.25};
    for (int i = 0; i < 6; i++) {
        int is, ic;
        double s = nsqrt(vals[i], &is), c = ncbrt(vals[i], &ic);
        printf("%10.3f  sqrt=%.9f (%2d it, err %.1e)  cbrt=%.9f (%2d it)\n",
               vals[i], s, is, fabs(s * s - vals[i]), c, ic);
    }
    int it;
    double golden = (1 + nsqrt(5, &it)) / 2;
    printf("golden ratio %.12f\n", golden);
    return 0;
}
