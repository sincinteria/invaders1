bin_PROGRAMS = emu_invaders
# -Werror
emu_invaders_SOURCES = main.c emu.c emu-ports.c emu-screen.c emu-bios.c emu-keyboard.c emu-shifter.c emu-sound.c invaders.rom.h

# Base compiler flags
BASE_CFLAGS = $(GTK3_CFLAGS) $(SDL2_CFLAGS) -fpic -Wall -Werror -Wextra -Walloca -I../8080/src -I../rom

# Conditional sanitizer flags based on platform
if USE_SANITIZERS
# Linux/GCC - use sanitizers for better debugging
SANITIZER_CFLAGS = -fsanitize=undefined -fno-sanitize-recover=all -fsanitize=float-divide-by-zero -fsanitize=float-cast-overflow
else
# macOS/other - no sanitizers to avoid compatibility issues
SANITIZER_CFLAGS =
endif

emu_invaders_CFLAGS = $(BASE_CFLAGS) $(SANITIZER_CFLAGS)
emu_invaders_LDADD = $(GTK3_LIBS) $(SDL2_LIBS) ../8080/src/libemu_8080.la
