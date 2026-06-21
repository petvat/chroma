#include "sdl_ui.h"
#include "ui/color.h"
#include "utils/logger/logger.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    TTF_Font *font_large;
    TTF_Font *font_small;
} UI_SDL_Ctx;

// Forward declarations
static void draw_bg(SDL_Renderer *r);

static void draw_frame(const UIFrame *frame, UI_SDL_Ctx *ctx);

/// @brief TODO: Generalize?
/// @param r
/// @param waveform
/// @param waveform_size
static void draw_waveform(SDL_Renderer *r, float *waveform, int waveform_size);
static void draw_txt(SDL_Renderer *r, TTF_Font *font, char *txt,
                     SDL_Color color);

void *ui_sdl_alloc(void) {
    UI_SDL_Ctx *ctx = calloc(1, sizeof(UI_SDL_Ctx));
    return ctx;
}

bool ui_sdl_init(void *vctx, int width, int height, const char *title) {
    UI_SDL_Ctx *ctx = (UI_SDL_Ctx *)vctx;

    if (TTF_Init() < 0) {
        return false;
    }

    ctx->window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED,
                                   SDL_WINDOWPOS_CENTERED, width, height,
                                   SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

    ctx->renderer = SDL_CreateRenderer(
        ctx->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!ctx->window || !ctx->renderer) {
        return false;
    }

    ctx->font_large =
        TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 72);
    ctx->font_small =
        TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 18);

    if (!ctx->font_large || !ctx->font_small) {
        return false;
    }

    return true;
}

void ui_sdl_draw(void *vctx, const UIFrame *frame) {
    UI_SDL_Ctx *ctx = (UI_SDL_Ctx *)vctx;

    draw_bg(ctx->renderer);
    draw_frame(frame, ctx);

    SDL_RenderPresent(ctx->renderer);
}

void ui_sdl_poll_events(void *ctx, bool *running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            *running = false;
    }
}

void ui_sdl_destroy(void *vctx) {
    UI_SDL_Ctx *ctx = (UI_SDL_Ctx *)vctx;

    if (ctx->renderer)
        SDL_DestroyRenderer(ctx->renderer);
    if (ctx->window)
        SDL_DestroyWindow(ctx->window);
    TTF_Quit();
    SDL_Quit();
    free(ctx);
}

static void draw_bg(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderClear(r);
}

/// @brief
/// @param frame
/// @param ctx
static void draw_frame(const UIFrame *frame, UI_SDL_Ctx *ctx) {

    // Draw chord name
    draw_txt(ctx->renderer, ctx->font_large, frame->chord, COLOR_WAVEFORM);
    // Draw wave form
    draw_waveform(ctx->renderer, frame->waveform, frame->waveform_size);
}

static void draw_txt(SDL_Renderer *r, TTF_Font *font, char *txt,
                     SDL_Color color) {

    if (!txt || txt[0] == '\0') {
        return;
    }

    SDL_Surface *surface = TTF_RenderText_Solid(font, txt, color);
    if (!surface) {
        printf("TTF_RenderText_Blended failed: %s\n", TTF_GetError());
        return;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(r, surface);
    if (!texture) {
        printf("SDL_CreateTextureFromSurface failed: %s\n", SDL_GetError());
        SDL_FreeSurface(surface);
        return;
    }

    int vw, vh;
    SDL_GetRendererOutputSize(r, &vw, &vh);

    SDL_Rect txtRect = {.x = (vw / 2) - (surface->w / 2),
                        .y = (vh / 3) - (surface->h / 2),
                        .w = surface->w,
                        .h = surface->h};
    SDL_FreeSurface(surface);
    SDL_RenderCopy(r, texture, NULL, &txtRect);
}

/// @brief Linear interpolation remapping.
/// @param value Value to remap
/// @param a Source domain lower bound
/// @param b Source domian upper bound
/// @param c Dest codomain lower bound
/// @param d Dest codomain upper bound
/// @return Remapped value
float remap(float value, float a, float b, float c, float d) {
    return c + (value - a) * (d - c) / (b - a);
}

static void draw_waveform(SDL_Renderer *r, float *waveform, int waveform_size) {
    int vw, vh;

    SDL_GetRendererOutputSize(r, &vw, &vh);

    // Waveform is 1/2 of vw. Waveform starts at 1/4 of vw

    float wf_w     = vw / 2;
    float wf_h_max = vh / 10;

    // Rect width is waveform total width / points it consists of
    float rect_w = wf_w / waveform_size;

    // x's starting point
    float x_s = vw / 4;
    // y's starting point (in the middle)
    float y_s = vh / 2;

    for (int i = 0; i < waveform_size; i++) {

        float dx = x_s + i * rect_w;

        // Rect height is point's magnitude remapped with linear interpolation
        float dh = remap(waveform[i], -1, 1, 0, wf_h_max);

        // Rect y position is starting point - half of the height
        float dy = y_s - (dh / 2);

        SDL_Rect rect = {.x = dx, .y = dy, .w = rect_w, .h = dh};

        set_render_color(r, COLOR_WAVEFORM);

        SDL_RenderDrawRect(r, &rect);

        SDL_RenderFillRect(r, &rect);
    }
}