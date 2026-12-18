#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    /* volatile prevents compile-time constant folding so the CPU executes the ops */
    volatile int a = INT_MIN; /* -2,147,483,648 (0x80000000) */
    volatile int b = -1;

    printf("INT_MIN       = %d (0x%08x)\n", a, (unsigned int)a);
    printf("-INT_MIN      = %d\n", -a);
    printf("abs(INT_MIN)  = %d\n", abs(a));
    printf("Computing INT_MIN / -1 ...\n");
    fflush(stdout);

    int q = a / b; /* UB! x86-64 idiv -> SIGFPE crash; ARM64 sdiv -> silently wraps to INT_MIN */
    printf("INT_MIN / -1  = %d\n", q);
    return 0;
}
