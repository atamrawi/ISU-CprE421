#!/usr/bin/env python3
"""
Portable helper for Module 3 Slide 52-55 demo:
1) Runs ./shield_canary multiple times to prove ASLR/PIE address randomization.
2) Inspects OS/binary protection flags cleanly across Linux (readelf/sysctl) and macOS (otool/codesign).
"""

import platform
import shutil
import signal
import subprocess
import sys
from pathlib import Path


def run_cmd(cmd):
    return subprocess.run(cmd, capture_output=True, text=True, check=False)


def describe_rc(rc: int) -> str:
    if rc < 0:
        sig = -rc
        try:
            name = signal.Signals(sig).name
        except ValueError:
            name = f"SIG{sig}"
        return f"terminated by signal {sig} ({name})"
    return f"exited with code {rc}"


def main():
    if len(sys.argv) >= 4 and sys.argv[1] == "--compare-smash":
        for label, p_str in [("Without canary (-fno-stack-protector)", sys.argv[2]),
                             ("With strong canary (-fstack-protector-strong)", sys.argv[3])]:
            p = Path(p_str)
            print(f"=== {label} ===")
            if not p.exists():
                print(f"  [missing {p}]")
                continue
            res = run_cmd([str(p.resolve()), "--smash", "A" * 40])
            if res.stdout.strip():
                print("  stdout:", res.stdout.strip())
            if res.stderr.strip():
                print("  stderr:", res.stderr.strip())
            print("  result:", describe_rc(res.returncode))
        return 0

    bin_path = Path(sys.argv[1] if len(sys.argv) > 1 else "./shield_canary")
    print(f"=== Platform: {platform.system()} ({platform.machine()}) ===")

    if platform.system() == "Linux":
        aslr = Path("/proc/sys/kernel/randomize_va_space")
        if aslr.exists():
            print(f"Kernel ASLR (/proc/sys/kernel/randomize_va_space): {aslr.read_text().strip()}")
        if shutil.which("readelf") and bin_path.exists():
            out = run_cmd(["readelf", "-lW", str(bin_path)]).stdout
            for line in out.splitlines():
                if "GNU_STACK" in line or "GNU_RELRO" in line or "Elf file type" in line:
                    print(" ", line.strip())
    elif platform.system() == "Darwin":
        print("macOS enables PIE, ASLR, and non-executable stack/heap by default on Mach-O binaries.")
        if shutil.which("otool") and bin_path.exists():
            out = run_cmd(["otool", "-hv", str(bin_path)]).stdout
            print(out.strip())

    if not bin_path.exists():
        print(f"[info] Compile first with `make all` to run live ASLR comparison on {bin_path}.")
        return 0

    print("\n=== Consecutive Runs (Watch Stack, Heap, .text, and libc Randomize!) ===")
    exe = str(bin_path.resolve())
    for i in range(1, 4):
        print(f"--- Run #{i} ---")
        res = run_cmd([exe])
        print(res.stdout.strip())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
