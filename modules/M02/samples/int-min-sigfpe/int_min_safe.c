#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

static bool safe_div_int(int a, int b, int *out) {
    if (b == 0) {
        return false; /* Division by zero */
    }
    if (a == INT_MIN && b == -1) {
        return false; /* Signed division overflow (+2,147,483,648 does not fit in 32-bit int) */
    }
    *out = a / b;
    return true;
}

int main(void) {
    int pairs[][2] = {
        {100, -5},
        {INT_MIN, 2},
        {INT_MIN, -1},
        {42, 0}
    };
    size_t n = sizeof(pairs) / sizeof(pairs[0]);

    for (size_t i = 0; i < n; i++) {
        int a = pairs[i][0], b = pairs[i][1], q = 0;
        if (safe_div_int(a, b, &q)) {
            printf("%d / %d = %d\n", a, b, q);
        } else {
            printf("%d / %d -> REJECTED safely (avoided UB / SIGFPE)\n", a, b);
        }
    }
    return 0;
}
