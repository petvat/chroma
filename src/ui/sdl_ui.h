#ifndef UI_SDL_H
#define UI_SDL_H

#include "ui.h"

/// @brief Allocates a UI_SDL_Ctx and returns it as void*. Caller must call `ui_sdl_destroy` to free resources.
/// @param
/// @return
void *ui_sdl_alloc(void);

/// @brief Initializes SDL window and renderer.
/// @param ctx
/// @param width
/// @param height
/// @param title
/// @return
bool ui_sdl_init(void *ctx, int width, int height, const char *title);

/// @brief Polls SDL events and updates running status.
/// @param ctx
/// @param running
void ui_sdl_poll_events(void *ctx, bool *running);

/// @brief Draw a frame
/// @param ctx
/// @param frame
void ui_sdl_draw(void *ctx, const UIFrame *frame);

/// @brief Frees resources allocated by `ui_sdl_alloc` and quits SDL.
/// @param ctx 
void ui_sdl_destroy(void *ctx);

#endif
