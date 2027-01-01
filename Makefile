# Run in a Windows x64 MinGW-w64 UCRT shell with clang and Python 3.
CC = clang
CRT ?= ucrt
CFLAGS = -O2 -Wall -Wextra
BOOTFLAGS = -DBOOT -D_UCRT -ffreestanding -fno-stack-protector -nostdlib
CRTFLAGS = -Wl,--entry,entry -Wl,--subsystem,console -l$(CRT) -lkernel32
HEADERS := $(wildcard src/*/*.h)
.PHONY: all sample check test verify clean split static
.DELETE_ON_ERROR:
RUNTIME := lib/libtgecrt.a
CRT_SRC := runtime/common/int128.c runtime/common/atomic.c runtime/math/long_double.c runtime/stdio/strfrom.c runtime/common/assert.c runtime/windows/locale.c runtime/common/strtold.c runtime/math/complex.c runtime/windows/fenv.c runtime/math/narrow.c runtime/math/elementary.c runtime/math/conversion.c runtime/math/representation.c runtime/windows/threads.c runtime/windows/sync.c runtime/stdio/format.c runtime/common/integer.c runtime/common/utf8.c runtime/math/c23.c runtime/windows/time.c
CRT_OBJ := $(CRT_SRC:.c=.o)
CRT_HEADERS := src/core/int128.h src/core/format.h $(wildcard include/*.h)

.PHONY: runtime
all: tge.exe $(RUNTIME)
runtime: $(RUNTIME)

$(CRT_OBJ): %.o: %.c tge.exe $(CRT_HEADERS)
	./tge.exe cc -ffreestanding -O0 -c $< -o $@

$(RUNTIME): $(CRT_OBJ) tge.exe Makefile
	./tge.exe archive -o $@ $(CRT_OBJ)

tge.exe: src/driver/tge.c $(HEADERS) Makefile
	$(CC) $(CPPFLAGS) -std=gnu17 $(CFLAGS) $(BOOTFLAGS) $< $(LDFLAGS) $(LDLIBS) $(CRTFLAGS) -o $@

sample: enum-demo.exe
-include enum-demo.d

enum-demo.exe: examples/enum-demo.c tge.exe $(RUNTIME) $(wildcard lib/*.a)
	./tge.exe cc -MD -MP -MF enum-demo.d -o $@ $<

check: enum-demo.exe
	./enum-demo.exe

split: tge.exe $(RUNTIME)
	$(MAKE) -f examples/Makefile.split
static: tge.exe $(RUNTIME)
	$(MAKE) -f examples/Makefile.static

test verify compare winabi selfhost selfhost-verify clean: export MSYS2_ARG_CONV_EXCL = *
test: tge.exe $(RUNTIME)
	cmd.exe /d /c tests\test.cmd

verify: tge.exe $(RUNTIME)
	cmd.exe /d /c tests\verify.cmd

.PHONY: winabi
winabi: tge.exe $(RUNTIME)
	python tests/windows_abi.py
	python tests/windows_api.py

.PHONY: compare
compare: tge.exe $(RUNTIME)
	python tests/differential/run.py

ifeq ($(OS),Windows_NT)
clean:
	cmd.exe /d /c "for %F in (tge.exe enum-demo.d enum-demo.exe example.o example.d fact.o fact.d libfact.a split-example.exe static-example.exe $(subst /,\,$(CRT_OBJ) $(RUNTIME))) do @if exist %F del /q %F"
else
clean:
	rm -f tge.exe enum-demo.d enum-demo.exe example.o example.d fact.o fact.d libfact.a split-example.exe static-example.exe $(CRT_OBJ) $(RUNTIME)
endif

.PHONY: selfhost selfhost-verify
selfhost: tge.exe
	python tools/selfhost.py $(CRT_SRC)

selfhost-verify: tge.exe
	python tools/selfhost.py --verify $(CRT_SRC)

.PHONY: dll-test
dll-test: tge.exe $(RUNTIME)
	python tests/dll_exports.py
	python tests/dll_imports.py
