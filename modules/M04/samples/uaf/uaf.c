#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    char *pointer = malloc(100);
    if (!pointer) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    const char *input = (argc > 1) ? argv[1] : "This is a test!";
    snprintf(pointer, 100, "%s", input);
    printf("Heap chunk [%p] holds: \"%s\" (stack var &pointer = %p)\n", (void *)pointer, pointer, (void *)&pointer);

    free(pointer);
    printf("Heap chunk [%p] has been freed! (&pointer is still %p)\n", (void *)pointer, (void *)&pointer);

    printf("Dangling read: pointer = %s\n", pointer);
    return 0;
}
