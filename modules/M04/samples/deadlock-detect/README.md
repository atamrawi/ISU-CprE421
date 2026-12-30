# Deadlock Detection & Prevention Demo — Slides 13–14, 44

**Goal (3 minutes):** Run the complete uncropped C two-mutex deadlock (`deadlock_vuln.c`), detect the lock-order inversion automatically with **ThreadSanitizer**, inspect a hung Java deadlock with **`jstack`**, and verify **Global Lock Ordering + `trylock` backoff** fixes.

## Classroom Walkthrough

1. **Build all C targets:**
   ```bash
   make all
   ```
2. **Catch the Deadlock Lock-Order Inversion with TSan:**
   ```bash
   make demo-tsan
   ```
   * Runs `--check-order` so Thread 1 and Thread 2 don't even overlap—yet TSan *still* reports `WARNING: ThreadSanitizer: lock-order-inversion (potential deadlock)` showing the exact `lock1` / `lock2` cycle! (Run `./deadlock_vuln` directly to observe the live indefinite hang.)
3. **Verify the Fixed C Version Under TSan:**
   ```bash
   make demo-fixed
   ```
   * `ordered_worker` (Global Lock Ordering) and `trylock_worker` (`pthread_mutex_trylock` + backoff) complete cleanly with zero warnings.
4. **Optional Java `jstack` Live Inspection (if JDK is installed):**
   ```bash
   java DeadlockExample.java &
   jstack $! | grep -A 25 "Found one Java-level deadlock"
   kill %1
   java DeadlockFixed.java
   ```

## Clean Up
```bash
make clean
```
