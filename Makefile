M1CC ?= m1cc
PREFIX ?= $(HOME)/.local
LIBCDIR := $(abspath $(PREFIX))/lib/micro1

SOURCES := $(wildcard lib/*.c)
ASM := $(wildcard lib/*.s)
OBJECTS := $(patsubst lib/%.c,build/lib/%.s,$(SOURCES)) $(patsubst lib/%.s,build/lib/%.s,$(ASM))

.PHONY: all install check clean

all: $(OBJECTS)

build/lib:
	mkdir -p $@

build/lib/%.s: lib/%.c lib/heap.h $(wildcard include/*.h) | build/lib
	$(M1CC) -S -Iinclude -o $@ $<

build/lib/%.s: lib/%.s | build/lib
	cp $< $@

install: all
	install -d $(LIBCDIR)/include $(LIBCDIR)/lib
	install -m644 include/*.h $(LIBCDIR)/include/
	install -m644 $(OBJECTS) $(LIBCDIR)/lib/

check: all
	M1CC="$(M1CC)" python3 test/run.py

clean:
	rm -rf build
