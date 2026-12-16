/*
 * fmt_part1.c — Baseline implementation of printMsg.
 * Meets functional spec on happy-path inputs, crashes on NULL or missing args.
 */
#include <stdio.h>

void printMsg(FILE *file, char *msg) {
    fprintf(file, msg);
    fflush(file);
}

int main(int argc, char **argv) {
    FILE *file = fopen(argv[1], "w");
    char *msg = argv[2];
    printMsg(file, msg);
    fclose(file);
    return 0;
}
