#ifndef AUDIO_H
#define AUDIO_H
#include <stdbool.h>


typedef struct {
    bool (*init)(void *ctx, int sample_rate, int bck_buffer_size);
    void (*stop)(void *ctx);
    void (*destroy)(void *ctx);
    void *ctx;
    int sample_rate;
} AudioBackend;

#endif