CC ?= cc

.PHONY: all asm-o0 asm-o2 check clean

all: asm-o0 asm-o2

asm-o0: dse_password.c
	$(CC) -O0 -S -o dse_O0.s $<

asm-o2: dse_password.c
	$(CC) -O2 -S -o dse_O2.s $<

check: all
	@echo "=== Checking whether memset / zeroing appears in -O2 assembly ==="
	@grep -n -E "auth_vulnerable|auth_safe|memset|bzero" dse_O2.s || true
	@echo ""
	@echo "Inspect dse_O2.s: auth_vulnerable drops memset(), while auth_safe retains zero stores."

clean:
	rm -f dse_O0.s dse_O2.s
