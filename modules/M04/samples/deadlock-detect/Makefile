CC ?= cc
CFLAGS = -Wall -Wextra -g -O1 -pthread

.PHONY: all demo-tsan demo-fixed clean

all: deadlock_vuln deadlock_vuln_tsan deadlock_fixed

deadlock_vuln: deadlock_vuln.c
	$(CC) $(CFLAGS) -o $@ $<

deadlock_vuln_tsan: deadlock_vuln.c
	$(CC) $(CFLAGS) -fsanitize=thread -o $@ $<

deadlock_fixed: deadlock_fixed.c
	$(CC) $(CFLAGS) -fsanitize=thread -o $@ $<

demo-tsan: deadlock_vuln_tsan
	@echo "=== Catching lock-order inversion with TSan (even without a hang!) ==="
	-TSAN_OPTIONS="detect_deadlocks=1 halt_on_error=1" ./deadlock_vuln_tsan --check-order

demo-fixed: deadlock_fixed
	@echo "=== Running global lock-ordering + tryLock fixes under TSan ==="
	./deadlock_fixed

clean:
	rm -rf deadlock_vuln deadlock_vuln_tsan deadlock_fixed *.class *.dSYM
