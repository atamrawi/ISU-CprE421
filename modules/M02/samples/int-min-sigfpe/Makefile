CC ?= cc
CFLAGS := -Wall -Wextra -O0 -g
UBSAN_FLAGS := -fsanitize=undefined -fno-sanitize-recover=undefined

.PHONY: all run run-ubsan run-safe clean

all: int_min_sigfpe int_min_ubsan int_min_safe

int_min_sigfpe: int_min_sigfpe.c
	$(CC) $(CFLAGS) $< -o $@

int_min_ubsan: int_min_sigfpe.c
	$(CC) $(CFLAGS) $(UBSAN_FLAGS) $< -o $@

int_min_safe: int_min_safe.c
	$(CC) $(CFLAGS) $< -o $@

run: int_min_sigfpe
	./int_min_sigfpe

run-ubsan: int_min_ubsan
	./int_min_ubsan

run-safe: int_min_safe
	./int_min_safe

clean:
	rm -f int_min_sigfpe int_min_ubsan int_min_safe
