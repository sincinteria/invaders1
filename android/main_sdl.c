#include <SDL.h>
#include "emu.h"
#include "emu-screen.h"

#define W 224
#define H 256

/* Pilot: lewo/prawo = ruch, OK lub Play = strzał, góra = moneta, dół = start */
static int map_key(SDL_Scancode s) {
    switch (s) {
    case SDL_SCANCODE_LEFT: return GDK_KEY_Left;
    case SDL_SCANCODE_RIGHT: return GDK_KEY_Right;
    case SDL_SCANCODE_SELECT: case SDL_SCANCODE_RETURN:
    case SDL_SCANCODE_SPACE: case SDL_SCANCODE_AUDIOPLAY: return GDK_KEY_space;
    case SDL_SCANCODE_UP: return GDK_KEY_i;
    case SDL_SCANCODE_DOWN: return GDK_KEY_1;
    default: return 0;
    }
}

static int map_button(int b) {
    switch (b) {
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: return GDK_KEY_Left;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: return GDK_KEY_Right;
    case SDL_CONTROLLER_BUTTON_A: return GDK_KEY_space;
    case SDL_CONTROLLER_BUTTON_DPAD_UP: case SDL_CONTROLLER_BUTTON_BACK: return GDK_KEY_i;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: case SDL_CONTROLLER_BUTTON_START: return GDK_KEY_1;
    default: return 0;
    }
}

static void draw(const unsigned char *vram, uint32_t *px) {
    for (int x = 0; x < W; x++)
        for (int i = 0; i < H; i++) {
            int y = H - 1 - i;
            uint32_t color = 0xFFFFFFFF;
            if (y >= 32 && y < 64) color = 0xFFFF0000;
            else if ((y >= 184 && y < 240) || (y >= 240 && x >= 16 && x < 134)) color = 0xFF00FF00;
            px[y * W + x] = (vram[x * 32 + i / 8] >> (i % 8)) & 1 ? color : 0xFF000000;
        }
}

int main(int argc, char *argv[]) {
    static uint32_t px[W * H];
    (void)argc; (void)argv;
    Emulator *emu = emu_new();   /* inicjuje też dźwięk */
    if (SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) return 1;
    SDL_Window *win = SDL_CreateWindow("Invaders", 0, 0, W * 3, H * 3, SDL_WINDOW_FULLSCREEN_DESKTOP);
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_PRESENTVSYNC);
    SDL_RenderSetLogicalSize(ren, W, H);
    SDL_Texture *tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, W, H);
    Uint32 last = SDL_GetTicks();
    for (int run = 1, paused = 0; run;) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) run = 0;
            else if (e.type == SDL_APP_WILLENTERBACKGROUND) { paused = 1; SDL_PauseAudio(1); }
            else if (e.type == SDL_APP_DIDENTERFOREGROUND) { paused = 0; SDL_PauseAudio(0); }
            else if (e.type == SDL_CONTROLLERDEVICEADDED) SDL_GameControllerOpen(e.cdevice.which);
            else if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
                int k = map_key(e.key.keysym.scancode);
                if (k) emu_handle_keyboard(emu, k, e.type == SDL_KEYDOWN);
            } else if (e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP) {
                int k = map_button(e.cbutton.button);
                if (k) emu_handle_keyboard(emu, k, e.type == SDL_CONTROLLERBUTTONDOWN);
            }
        }
        Uint32 now = SDL_GetTicks(), diff = now - last;
        last = now;
        if (paused) { SDL_Delay(50); continue; }
        if (diff > 50) diff = 50;
        emu_execute(emu, diff * (CPU_8080_HZ / 1000));
        draw(emu->memory + 0x2400, px);
        SDL_UpdateTexture(tex, NULL, px, W * sizeof(px[0]));
        SDL_RenderClear(ren);
        SDL_RenderCopy(ren, tex, NULL, NULL);
        SDL_RenderPresent(ren);
        SDL_Delay(1);
    }
    emu_free(emu);
    SDL_Quit();
    return 0;
}
