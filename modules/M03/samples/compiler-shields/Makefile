CC ?= cc
CFLAGS_BASE = -Wall -Wextra -g

.PHONY: all demo-aslr demo-canary clean

all: shield_canary shield_nocanary

shield_canary: shield_probe.c
	$(CC) $(CFLAGS_BASE) -D_FORTIFY_SOURCE=0 -fPIE -fstack-protector-strong -o $@ $<

shield_nocanary: shield_probe.c
	$(CC) $(CFLAGS_BASE) -D_FORTIFY_SOURCE=0 -fno-stack-protector -o $@ $<

demo-aslr: shield_canary
	python3 inspect_shields.py ./shield_canary

demo-canary: shield_canary shield_nocanary
	python3 inspect_shields.py --compare-smash ./shield_nocanary ./shield_canary

clean:
	rm -f shield_canary shield_nocanary
