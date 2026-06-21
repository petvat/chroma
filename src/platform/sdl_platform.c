#include "audio/sdl_audio.h"
#include "config/config.h"
#include "core/chord.h"
#include "core/dsp.h"
#include "core/ringbuffer.h"
#include "platform.h"
#include "stdbool.h"
#include "string.h"
#include "ui/sdl_ui.h"
#include "utils/logger/logger.h"
#include <SDL2/SDL.h>

// TODO: Clean up.

// Accumulated chroma vector
static float chroma_accum[12]          = {0};
static int frame_count                 = 0;
static const int chroma_accum_n_frames = 5;
static UIFrame frame                   = {.chord = ""};

Platform platform_create(int rbuffer_size, int sample_rate) {
    Platform p = {0};

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        printf("ERR! SDL_Init failed: %s\n", SDL_GetError());
    }

    p.audioBuffer = ringbuffer_alloc(rbuffer_size);

    p.audio = (AudioBackend){.init    = audio_sdl_init,
                             .destroy = audio_sdl_destroy,
                             .ctx     = audio_sdl_alloc(p.audioBuffer),
                             .stop    = audio_sdl_stop,

                             .sample_rate = sample_rate};

    p.ui = (UIBackend){.draw        = ui_sdl_draw,
                       .poll_events = ui_sdl_poll_events,
                       .ctx         = ui_sdl_alloc(),
                       .destroy     = ui_sdl_destroy,
                       .init        = ui_sdl_init};
    return p;
}

void platform_run(Platform *p) {

    bool running = true;

    while (running) {
        // Poll UI events
        p->ui.poll_events(p->ui.ctx, &running);

        // Read samples from ring buffer written by audio thread
        float samples[c_NUM_SAMPLES];
        // Minimum sample size
        if (!ringbuffer_read(p->audioBuffer, samples, c_NUM_SAMPLES)) {
            // TODO: Should draw here
            continue;
        };

        float magn_spectrum[c_NUM_SAMPLES / 2];
        float waveform[c_NUM_SAMPLES];
        float chroma[12];

        // Max sample amplitude
        // And compute waveform
        float max_sample = 0.0f;
        for (int i = 0; i < c_NUM_SAMPLES; i++) {
            float a = fabsf(samples[i]);
            if (a > max_sample)
                max_sample = a;
        }
        log_msg(LOG_DEBUG, "max input sample amplitude = %f\n", max_sample);

        frame.waveform = samples;
        frame.waveform_size = c_NUM_SAMPLES;

        if (max_sample < c_NOISE_FLOOR) {
            log_msg(LOG_DEBUG, "Noise - ignored. Level: %f\n", max_sample);
            // TODO: Keep last chord
        } else {
            float windowed[c_NUM_SAMPLES];
            memcpy(windowed, samples, sizeof(windowed));

            apply_hann_window(windowed, c_NUM_SAMPLES);

            dsp_fft(windowed, c_NUM_SAMPLES, magn_spectrum);

            // TODO: Remove
            // log_msg(LOG_DEBUG, "MAGN SPECTRUM (first 50 bins):\n");
            // for (int i = 0; i < 50; i++) {
            //     log_msg(LOG_DEBUG, "  bin %d (%.1f Hz): %.4f\n", i,
            //             i * ((float)p->audio.sample_rate / c_NUM_SAMPLES),
            //             magn_spectrum[i]);
            // }

            compute_chroma(magn_spectrum, c_NUM_SAMPLES / 2,
                           p->audio.sample_rate, chroma);

            for (int i = 0; i < 12; i++) {
                chroma_accum[i] += chroma[i];
            }
            frame_count++;

            if (frame_count == chroma_accum_n_frames) {

                for (int i = 0; i < 12; i++)
                    chroma_accum[i] /= chroma_accum_n_frames;
                Chord c = detect_chord(chroma_accum);
                // reset
                for (int i = 0; i < 12; i++)
                    chroma_accum[i] = 0;
                frame_count = 0;

                if (!c.found) {
                    printf("INFO: No chord detected\n");
                } else {
                    printf("INFO: Detected chord: %s %s\n", c.root_name,
                           c.quality);

                    char result[32];
                    snprintf(result, sizeof(result), "%s%s", c.root_name,
                             c.quality);

                    log_msg(LOG_DEBUG, "RESULT: %s", result);
                    frame.chord = result;
                }
            }
        }
        p->ui.draw(p->ui.ctx, &frame);
    }
}

void platform_destroy(Platform *p) {
    p->audio.stop(p->audio.ctx);
    p->audio.destroy(p->audio.ctx);
    p->ui.destroy(p->ui.ctx);
}