# Demo: `INT_MIN / -1` Anomaly (`SIGFPE` on x86-64 vs. Silent Wrap on ARM64)

Demonstrates why `INT_MIN` (`-2,147,483,648`, `0x80000000`) is asymmetric in two's complement: `+2,147,483,648` cannot fit in a signed 32-bit `int`, making `-INT_MIN`, `abs(INT_MIN)`, and `INT_MIN / -1` **Undefined Behavior** in C/C++.

## Quick Run

```bash
make all
make run        # Unchecked binary
make run-ubsan  # Caught & trapped by UBSan on BOTH x86-64 and ARM64
make run-safe   # Safe division guard (checks b == 0 and a == INT_MIN && b == -1)
```

## Architecture Note (x86-64 vs. Apple Silicon ARM64)

- **x86 / x86-64 (Linux, Windows, Intel Mac):** The hardware `idiv` instruction traps on signed quotient overflow, immediately crashing the process with **`SIGFPE`** (`Floating point exception`) even though the divisor is `-1`, not `0`.
- **ARM64 (Apple Silicon Mac, AWS Graviton):** The hardware `sdiv` instruction does **not** raise `SIGFPE`; instead, `INT_MIN / -1` silently wraps back to `-2147483648` (`INT_MIN`).
- **With UBSan (`make run-ubsan`):** `-fsanitize=undefined -fno-sanitize-recover=undefined` catches and aborts on `-INT_MIN` and `INT_MIN / -1` deterministically on **every** architecture.
