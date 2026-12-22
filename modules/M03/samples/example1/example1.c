#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int passCheck = 0;
    char password[16];
    printf("Enter password: ");
    scanf("%s", password);
    
    if (strcmp(password, "secret")) {
        printf("\nWrong Password!\n");
    } else {
        printf("\nCorrect Password\n");
        passCheck = 1;
    }
    
    if (passCheck) {
        execl("/bin/cat", "cat", "/etc/shadow", NULL);
    }
    
    return 0;
}