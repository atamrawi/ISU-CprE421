CC ?= cc
CFLAGS_BASE = -Wall -Wextra -g

.PHONY: all vuln hardened demo-leak demo-crash demo-fixed clean

all: fmt_part1 fmt_part2 fmt_part3

fmt_part1: fmt_part1.c
	$(CC) $(CFLAGS_BASE) -Wno-format-security -o $@ $<

fmt_part2: fmt_part2.c
	$(CC) $(CFLAGS_BASE) -Wno-format-security -o $@ $<

fmt_part3: fmt_part3.c
	$(CC) $(CFLAGS_BASE) -Werror=format-security -o $@ $<

hardened:
	$(CC) $(CFLAGS_BASE) -O2 -Werror=format-security -D_FORTIFY_SOURCE=2 fmt_part2.c -o fmt_part2_hardened

demo-leak: fmt_part2
	./fmt_part2 /tmp/fmt_out.txt "AAAA.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p.%p"
	@echo "--- Contents of /tmp/fmt_out.txt ---"
	@cat /tmp/fmt_out.txt
	@echo ""

demo-crash: fmt_part2
	-./fmt_part2 /tmp/fmt_out.txt "%s.%s.%s.%s.%s.%s"

demo-fixed: fmt_part3
	./fmt_part3 /tmp/fmt_out.txt "AAAA.%p.%p.%p.%p"
	@echo "--- Contents of /tmp/fmt_out.txt (fixed) ---"
	@cat /tmp/fmt_out.txt
	@echo ""

clean:
	rm -f fmt_part1 fmt_part2 fmt_part3 fmt_part2_hardened /tmp/fmt_out.txt
