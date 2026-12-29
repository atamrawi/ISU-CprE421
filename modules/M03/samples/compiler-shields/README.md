# Compiler & OS Shields (`Canaries`, `ASLR/PIE`, `NX`) — Slides 52–55, 67

**Goal (3 minutes):** Observe **ASLR + PIE** randomizing stack, heap, `.text`, and `libc` addresses live across runs, and contrast `-fstack-protector-strong` (`SIGABRT` before `ret`) against `-fno-stack-protector`.

## Classroom Walkthrough

1. **Build protected and unprotected targets:**
   ```bash
   make all
   ```
2. **Watch ASLR + PIE Randomize Every Region Across 3 Runs:**
   ```bash
   make demo-aslr
   ```
   * Compare `Stack`, `Heap`, `.text`, and `libc` addresses across Runs 1, 2, and 3.
3. **Compare Stack Canary Enforcement:**
   ```bash
   make demo-canary
   ```
   * `-fstack-protector-strong` traps with **`SIGABRT`** (`*** stack smashing detected ***` on Linux / `Abort trap: 6` on macOS) *before* executing `ret`!

## Clean Up
```bash
make clean
```
