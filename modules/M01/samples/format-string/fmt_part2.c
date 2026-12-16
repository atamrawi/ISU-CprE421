/*
 * fmt_part2.c — Defensive NULL checks added, still vulnerable to CWE-134.
 * Note: Passing user-controlled `msg` as the format argument to fprintf() lets an
 * attacker leak stack memory (%p) or crash the process (%s), even with ASLR ON.
 */
#include <stdio.h>

void printMsg(FILE *file, const char *msg) {
    volatile unsigned long secret_pin = 0x1337cafeUL;
    (void)secret_pin; /* Sits in the local stack frame for demonstration */

    if (file == NULL) {
        printf("%s", "File is NULL\n");
    } else if (msg == NULL) {
        printf("%s", "Message is NULL\n");
    } else {
        fprintf(file, msg);
        fflush(file);
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <filename> <message>\n", argv[0]);
        return 0;
    }

    FILE *file = fopen(argv[1], "w");
    if (file == NULL) {
        printf("Failed to open file %s\n", argv[1]);
        return 1;
    }

    const char *msg = argv[2];
    printMsg(file, msg);
    fclose(file);
    return 0;
}
