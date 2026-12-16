/*
 * dse_password.c — CWE-14: Compiler Removal of Code to Clear Buffers (Slide 56).
 * Compile with -O0 vs -O2 (locally or at https://godbolt.org/) to compare assembly.
 */
#include <stddef.h>
#include <string.h>

/* External stubs keep the authentication result observable to the optimizer. */
extern void read_secret(char *buf, size_t len);
extern int verify_token(const char *input, const char *secret);

/*
 * VULNERABLE at -O2:
 * Because `password` is never read after memset(), the optimizer treats the
 * wipe as a Dead Store under the C "as-if" rule and deletes it completely!
 */
int auth_vulnerable(const char *input) {
    char password[64];
    read_secret(password, sizeof(password));
    int ok = verify_token(input, password);
    memset(password, 0, sizeof(password));
    return ok;
}

/*
 * SAFE at -O2:
 * Writing through a volatile pointer forces the compiler to emit every zero
 * store. On modern systems prefer explicit_bzero() or C23 memset_explicit().
 */
static void secure_zero(void *ptr, size_t len) {
    volatile unsigned char *p = (volatile unsigned char *)ptr;
    while (len--) {
        *p++ = 0;
    }
}

int auth_safe(const char *input) {
    char password[64];
    read_secret(password, sizeof(password));
    int ok = verify_token(input, password);
    secure_zero(password, sizeof(password));
    return ok;
}
