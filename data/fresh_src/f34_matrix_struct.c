#include <stdio.h>

/* Fixed-size matrix struct: multiply, transpose, determinant (3x3) and matrix power. */
struct m3 { long a[3][3]; };

static struct m3 mul(struct m3 x, struct m3 y) {
    struct m3 r = {{{0}}};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++) r.a[i][j] += x.a[i][k] * y.a[k][j];
    return r;
}

static struct m3 transpose(struct m3 x) {
    struct m3 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) r.a[i][j] = x.a[j][i];
    return r;
}

static long det(struct m3 m) {
    long (*a)[3] = m.a;
    return a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
           a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
}

static void print(const char *name, struct m3 m) {
    printf("%s:\n", name);
    for (int i = 0; i < 3; i++) printf("  %6ld %6ld %6ld\n", m.a[i][0], m.a[i][1], m.a[i][2]);
}

int main(void) {
    struct m3 A = {{{2, -1, 0}, {1, 3, 2}, {0, 1, 4}}};
    struct m3 B = {{{1, 0, 2}, {0, 1, 0}, {3, 0, 1}}};
    print("A*B", mul(A, B));
    print("(A*B)^T", transpose(mul(A, B)));
    print("B^T*A^T", mul(transpose(B), transpose(A)));
    printf("det A=%ld det B=%ld det AB=%ld\n", det(A), det(B), det(mul(A, B)));
    struct m3 F = {{{1, 1, 0}, {1, 0, 0}, {0, 0, 1}}}, P = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}};
    for (int i = 0; i < 30; i++) P = mul(P, F);
    printf("fib(30) via matrix power: %ld\n", P.a[0][1]);
    return 0;
}
