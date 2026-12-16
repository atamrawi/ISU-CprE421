# Compiler Optimization Trap (`CWE-14` Dead Store Elimination) — Slide 56

**Goal (2 minutes):** Show that even when a developer explicitly clears sensitive secrets from memory (`memset(password, 0, sizeof(password))`), an optimizing compiler (`-O2`) can legally delete that defensive call—leaving secrets on the stack.

## Option A: Live in Compiler Explorer (Recommended in Class)
1. Open <https://godbolt.org/>.
2. Select **C** and **x86-64 gcc** (or **clang**).
3. Paste [`dse_password.c`](dse_password.c).
4. Set flags to `-O0`: both `auth_vulnerable` and `auth_safe` emit zeroing instructions.
5. Change flags to `-O2`:
   * `auth_vulnerable()` **completely removes `memset`** (`CWE-14`)!
   * `auth_safe()` preserves the volatile byte-by-byte zero stores.

## Option B: Local Assembly Diff
```bash
make check
```
Open `dse_O0.s` and `dse_O2.s` side-by-side to inspect the exact compiler instructions.

## Key Lesson
* Never rely on plain `memset()` to scrub secrets.
* Use `explicit_bzero()` (BSD/glibc), `SecureZeroMemory()` (Windows), or **C23 `memset_explicit()`**.
