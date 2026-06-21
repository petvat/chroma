
#include <SDL2/SDL_audio.h>
#include <core/ringbuffer.h>
#include <stdio.h>

typedef struct {
    SDL_AudioDeviceID id;
    RingBuffer *audioBuffer;
    int sample_rate;
} Audio_SDL_Ctx;

void audio_sdl_callback(void *userdata, Uint8 *stream, int len) {
    RingBuffer *rb = (RingBuffer *)userdata;
    float *samples = (float *)stream;
    int count      = len / sizeof(float);

    ringbuffer_write(rb, samples, count);
    printf("DEBUG: Received audio callback with %d samples\n", count);
}

void *audio_sdl_alloc(RingBuffer *audioBuffer) {
    Audio_SDL_Ctx *ctx = malloc(sizeof(Audio_SDL_Ctx));

    *ctx = (Audio_SDL_Ctx){
        .id          = 0,
        .audioBuffer = audioBuffer,
        .sample_rate = 0,
    };

    return ctx;
}

void audio_sdl_start(void *vctx) {
    Audio_SDL_Ctx *ctx = (Audio_SDL_Ctx *)vctx;
    SDL_PauseAudioDevice(ctx->id, 0);
}

void audio_sdl_stop(void *vctx) {
    Audio_SDL_Ctx *ctx = (Audio_SDL_Ctx *)vctx;
    SDL_PauseAudioDevice(ctx->id, 1);
}

/// @brief
/// @param ctx
/// @param sample_rate Sample rate
/// @param bck_buffer_size Size of the SDL internal buffer
/// @return
bool audio_sdl_init(void *ctx, int sample_rate, int bck_buffer_size) {
    Audio_SDL_Ctx *s = (Audio_SDL_Ctx *)ctx;

    printf("SDL audio driver: %s\n", SDL_GetCurrentAudioDriver());

    int n = SDL_GetNumAudioDevices(1);
    printf("Input devices found: %d\n", n);
    for (int i = 0; i < n; i++) {
        printf("  [%d] %s\n", i, SDL_GetAudioDeviceName(i, 1));
    }

    SDL_AudioSpec req = {.freq     = sample_rate,
                         .format   = AUDIO_F32,
                         .channels = 1,
                         .samples  = bck_buffer_size,
                         .callback = audio_sdl_callback,
                         .userdata = s->audioBuffer};
    SDL_AudioSpec ac;

    
    s->id = SDL_OpenAudioDevice(NULL, SDL_TRUE, &req, &ac, 0);

    printf("Obtained: Format = %d Channels = %d Freq = %d Samples = %d\n",
       ac.format, ac.channels, ac.freq, ac.samples);

    if (s->id == 0) {
        printf("SDL_OpenAudioDevice failed: %s\n", SDL_GetError());
    }

        SDL_PauseAudioDevice(s->id, 0);
    return s->id != 0;
}

void audio_sdl_destroy(void *vctx) {
    Audio_SDL_Ctx *ctx = (Audio_SDL_Ctx *)vctx;
    SDL_PauseAudioDevice(ctx->id, 1);
    SDL_CloseAudioDevice(ctx->id);
    free(ctx);
};
