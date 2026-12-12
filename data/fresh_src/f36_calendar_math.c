#include <stdio.h>

/* Leap years, day of year, weekday (Zeller), and days between two dates. */
struct date { int y, m, d; };

static int leap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

static int day_of_year(struct date t) {
    static const int cum[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    return cum[t.m - 1] + t.d + (t.m > 2 && leap(t.y));
}

static long days_from_epoch(struct date t) {
    long days = 0;
    for (int y = 1900; y < t.y; y++) days += 365 + leap(y);
    return days + day_of_year(t) - 1;
}

static const char *weekday(struct date t) {
    static const char *names[] = {"Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
    int m = t.m, y = t.y;
    if (m < 3) { m += 12; y--; }
    int k = y % 100, j = y / 100;
    int h = (t.d + 13 * (m + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
    return names[h];
}

int main(void) {
    struct date ds[] = {{1969, 7, 20}, {2000, 2, 29}, {2024, 12, 31}, {1900, 3, 1}, {2038, 1, 19}};
    for (int i = 0; i < 5; i++)
        printf("%04d-%02d-%02d day %3d of the year, a %s\n", ds[i].y, ds[i].m, ds[i].d, day_of_year(ds[i]), weekday(ds[i]));
    printf("days 1969-07-20 -> 2024-12-31: %ld\n", days_from_epoch(ds[2]) - days_from_epoch(ds[0]));
    int leaps = 0;
    for (int y = 1900; y <= 2100; y++) leaps += leap(y);
    printf("leap years 1900..2100: %d\n", leaps);
    return 0;
}
