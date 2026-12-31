#include <stdlib.h>
#include <stdio.h>
void main() {
    while (1) {
        void* mem = malloc(sizeof(char));
        if(mem == NULL) {
            return;
        }
        free(mem);
    }
}
