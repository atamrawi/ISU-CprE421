#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Demonstrates Slide 52-55 runtime shields:
 *  - Without args: prints runtime addresses of Stack, Heap, .text (main), and libc (printf)
 *                  so students can compare consecutive runs under ASLR + PIE.
 *  - With --smash <payload>: copies payload into char buf[16] to contrast
 *                            -fstack-protector-strong (SIGABRT) vs -fno-stack-protector.
 */
static void smash_target(const char *input) {
    char buf[16];
    strcpy(buf, input);
    printf("[smash_target] copied %zu bytes cleanly: \"%s\"\n", strlen(buf), buf);
}

int main(int argc, char **argv) {
    if (argc >= 3 && strcmp(argv[1], "--smash") == 0) {
        smash_target(argv[2]);
        printf("[main] returned normally from smash_target()\n");
        return 0;
    }

    int stack_var = 42;
    void *heap_ptr = malloc(32);

    printf("Stack  (&stack_var) : 0x%016llx\n", (unsigned long long)(uintptr_t)&stack_var);
    printf("Heap   (malloc(32))  : 0x%016llx\n", (unsigned long long)(uintptr_t)heap_ptr);
    printf(".text  (&main)       : 0x%016llx\n", (unsigned long long)(uintptr_t)&main);
    printf("libc   (&printf)     : 0x%016llx\n", (unsigned long long)(uintptr_t)&printf);

    free(heap_ptr);
    return 0;
}
