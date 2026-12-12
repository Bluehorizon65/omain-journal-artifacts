#include <stdio.h>
#include <math.h>

/* Shoelace area, perimeter, centroid and convexity for a few polygons. */
struct pt { double x, y; };
struct poly { const char *name; int n; struct pt v[8]; };

static double cross(struct pt o, struct pt a, struct pt b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int main(void) {
    struct poly ps[] = {
        {"square", 4, {{0, 0}, {4, 0}, {4, 4}, {0, 4}}},
        {"triangle", 3, {{0, 0}, {6, 0}, {3, 5}}},
        {"arrow", 7, {{0, 1}, {3, 1}, {3, 0}, {5, 2}, {3, 4}, {3, 3}, {0, 3}}},
        {"hexagon", 6, {{2, 0}, {4, 0}, {5, 2}, {4, 4}, {2, 4}, {1, 2}}},
    };
    for (int k = 0; k < 4; k++) {
        struct poly *p = &ps[k];
        double a2 = 0, per = 0, cx = 0, cy = 0;
        int pos = 0, neg = 0;
        for (int i = 0; i < p->n; i++) {
            struct pt u = p->v[i], w = p->v[(i + 1) % p->n];
            double c = u.x * w.y - w.x * u.y;
            a2 += c;
            cx += (u.x + w.x) * c;
            cy += (u.y + w.y) * c;
            per += hypot(w.x - u.x, w.y - u.y);
            double t = cross(u, w, p->v[(i + 2) % p->n]);
            if (t > 0) pos++; else if (t < 0) neg++;
        }
        double area = a2 / 2;
        printf("%-9s area=%6.2f perimeter=%6.3f centroid=(%.3f, %.3f) %s\n", p->name, fabs(area), per,
               cx / (6 * area), cy / (6 * area), (pos && neg) ? "concave" : "convex");
    }
    return 0;
}
