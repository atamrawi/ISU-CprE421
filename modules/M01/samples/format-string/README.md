# Format String Demo (`CWE-134`)

**Goal:** Show how defensive `NULL` checks in `fmt_part2.c` still permit stack memory disclosure (`%p`) and process crashes (`%s`), even with **ASLR enabled**, and how fixed format strings plus `-Werror=format-security` stop the vulnerability at compile time.

## Files
* `fmt_part1.c`: Minimal `printMsg` (crashes on `NULL`).
* `fmt_part2.c`: Adds `NULL` and `argc` checks (still passes `msg` as format string; includes `secret_pin = 0x1337cafe` on the stack).
* `fmt_part3.c`: Secure fix using `fprintf(file, "%s", msg)`.

## Classroom Walkthrough

1. **Build all three targets:**
   ```bash
   make all
   ```
2. **Confidentiality Leak (`%p`) — ASLR stays ON:**
   ```bash
   make demo-leak
   ```
   Point out `0x1337cafe` (secret stack variable), runtime stack/libc pointers (which can defeat ASLR), and `41414141` (`AAAA` in little-endian).
   *(Note: On 64-bit x86_64/ARM64 ABIs, the first several `%p` arguments come from CPU registers before walking stack slots.)*
3. **Availability Crash (`%s`):**
   ```bash
   make demo-crash
   ```
   Dereferencing an unmapped stack integer as a `char *` triggers `Segmentation fault`.
4. **Compiler Static Check & Hardening:**
   ```bash
   make hardened
   ```
   Observe `-Werror=format-security` **refusing to compile** `fmt_part2.c` before the binary ever ships!
5. **Verify the Safe Version:**
   ```bash
   make demo-fixed
   ```
   Prints `AAAA.%p.%p.%p.%p` verbatim with zero stack leaks.
