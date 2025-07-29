lib_LTLIBRARIES = libemu_8080.la
libemu_8080_la_SOURCES = emu-8080.c emu-8080.h

# Base compiler flags
BASE_CFLAGS = -shared -fpic -Wall -Werror -Wextra -Walloca

# Conditional flags based on platform
if USE_SANITIZERS
# Linux/GCC - use sanitizers for better debugging
SANITIZER_CFLAGS = -fno-sanitize-recover=all -fsanitize=float-divide-by-zero -fsanitize=float-cast-overflow
SANITIZER_LDFLAGS = -static-libasan
else
# macOS/other - no sanitizers to avoid compatibility issues
SANITIZER_CFLAGS =
SANITIZER_LDFLAGS =
endif

libemu_8080_la_CFLAGS = $(BASE_CFLAGS) $(SANITIZER_CFLAGS)
AM_LDFLAGS = $(SANITIZER_LDFLAGS)
