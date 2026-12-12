#include <stdio.h>
#include <string.h>

static const char DIG[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

static void to_base(unsigned long v, int b, char *out) {
    char tmp[72];
    int n = 0;
    do { tmp[n++] = DIG[v % b]; v /= b; } while (v);
    for (int i = 0; i < n; i++) out[i] = tmp[n - 1 - i];
    out[n] = '\0';
}

static unsigned long from_base(const char *s, int b) {
    unsigned long v = 0;
    for (; *s; s++) {
        const char *q = strchr(DIG, *s);
        v = v * b + (unsigned long)(q - DIG);
    }
    return v;
}

int main(void) {
    unsigned long values[] = {0, 7, 255, 1000, 65535, 3735928559UL, 123456789012UL};
    int bases[] = {2, 3, 8, 16, 36};
    char buf[72];
    for (int i = 0; i < 7; i++) {
        printf("%13lu:", values[i]);
        int ok = 1;
        for (int j = 0; j < 5; j++) {
            to_base(values[i], bases[j], buf);
            if (from_base(buf, bases[j]) != values[i]) ok = 0;
            if (bases[j] != 2) printf(" b%d=%s", bases[j], buf);
            else printf(" bits=%zu", strlen(buf));
        }
        printf(" %s\n", ok ? "" : "ROUNDTRIP-FAIL");
    }
    to_base(from_base("ZZ", 36), 10, buf);
    printf("ZZ in base 36 = %s\n", buf);
    return 0;
}
