#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Session {
    char username[28];
    int is_admin; // 0 = regular user, non-zero = admin (28 + 4 = 32 bytes)
};

struct Session *session = NULL;
char *feedback = NULL;

int main(void) {
    char line[128];

    while (1) {
        // Display current heap addresses
        printf("\n[ session = %p | feedback = %p ]\n> ", (void *)session, (void *)feedback);

        if (!fgets(line, sizeof(line), stdin)) break;

        // Start a regular user session
        if (strncmp(line, "login ", 6) == 0) {
            session = calloc(1, sizeof(struct Session));
            strncpy(session->username, line + 6, sizeof(session->username) - 1);
            printf("Logged in (is_admin = %d)\n", session->is_admin);
        }
        // End the current session and release its memory
        else if (strncmp(line, "logout", 6) == 0) {
            free(session);
            printf("Logged out.\n");
        }
        // Submit an anonymous 32-byte feedback message
        else if (strncmp(line, "feedback ", 9) == 0) {
            feedback = malloc(32);
            strncpy(feedback, line + 9, 31);
            feedback[31] = '\0';
            printf("Feedback submitted.\n");
        }
        // Open the admin panel
        else if (strncmp(line, "admin", 5) == 0) {
            if (session && session->is_admin) {
                printf("Admin panel unlocked!\n");
            } else {
                printf("Access denied.\n");
            }
        }
    }

    return 0;
}