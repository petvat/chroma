#ifndef SDL_AUDIO_H
#define SDL_AUDIO_H
#include "core/ringbuffer.h"
#include <SDL2/SDL_stdinc.h>

/// @brief Audio callback function for SDL audio recording.
/// @param userdata `RingBuffer`
/// @param stream 
/// @param len 
void audio_sdl_callback(void *userdata, Uint8 *stream, int len);

void *audio_sdl_alloc(RingBuffer *audioBuffer);

/// @brief Starts the audio thread and recording.
/// @param vctx 
/// @return 
void audio_sdl_start(void *vctx);

/// @brief Stops the audio thread and recording.
/// @param vctx 
void audio_sdl_stop(void *vctx);

/// @brief Initializes SDL audio device for recording. This will start the audio thread and begin writing samples to the provided ring buffer.
/// @param ctx
/// @param sample_rate
/// @param buffer_size
/// @return true if init successful
bool audio_sdl_init(void *ctx, int sample_rate, int buffer_size);


/// @brief Frees resources allocated by `audio_sdl_alloc`.
/// @param ctx 
void audio_sdl_destroy(void *ctx);

#endif