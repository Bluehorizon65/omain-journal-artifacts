#include <stdio.h>
#include <string.h>

/* Weighted course marks, ranking with ties (1,2,2,4 style) and per-component best student. */
struct student { char name[10]; int quiz, lab, exam; double total; int rank; };

int main(void) {
    struct student s[] = {
        {"Amara", 78, 90, 71, 0, 0}, {"Bruno", 88, 72, 80, 0, 0}, {"Chiara", 65, 95, 84, 0, 0},
        {"Dmitri", 91, 60, 77, 0, 0}, {"Esi", 70, 85, 88, 0, 0}, {"Farid", 88, 72, 80, 0, 0},
    };
    int n = 6;
    for (int i = 0; i < n; i++) s[i].total = 0.2 * s[i].quiz + 0.3 * s[i].lab + 0.5 * s[i].exam;
    for (int i = 1; i < n; i++) {
        struct student t = s[i];
        int j = i - 1;
        while (j >= 0 && (s[j].total < t.total || (s[j].total == t.total && strcmp(s[j].name, t.name) > 0))) {
            s[j + 1] = s[j];
            j--;
        }
        s[j + 1] = t;
    }
    for (int i = 0; i < n; i++) s[i].rank = (i > 0 && s[i].total == s[i - 1].total) ? s[i - 1].rank : i + 1;
    for (int i = 0; i < n; i++)
        printf("%d. %-7s quiz=%2d lab=%2d exam=%2d total=%.1f\n", s[i].rank, s[i].name, s[i].quiz, s[i].lab, s[i].exam, s[i].total);
    const char *comp[] = {"quiz", "lab", "exam"};
    for (int c = 0; c < 3; c++) {
        int best = 0;
        for (int i = 1; i < n; i++) {
            int v = c == 0 ? s[i].quiz : c == 1 ? s[i].lab : s[i].exam;
            int b = c == 0 ? s[best].quiz : c == 1 ? s[best].lab : s[best].exam;
            if (v > b) best = i;
        }
        printf("best %s: %s\n", comp[c], s[best].name);
    }
    double avg = 0;
    for (int i = 0; i < n; i++) avg += s[i].total;
    printf("class average %.2f\n", avg / n);
    return 0;
}
