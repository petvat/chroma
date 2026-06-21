#ifndef COLOR_H
#define COLOR_H

#include <SDL2/SDL.h>

static const SDL_Color COLOR_BG  = {255, 255, 255, 255}; // white
static const SDL_Color COLOR_TXT = {20, 20, 20, 255};    // ~black
static const SDL_Color COLOR_WAVEFORM = {3, 202, 252, 255};   // light blue


static inline void set_render_color(SDL_Renderer *r, SDL_Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
}

#endif