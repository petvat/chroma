#ifndef UI_H
#define UI_H
#include "stdbool.h"

typedef struct {
    char *chord;
    float *waveform;
    int waveform_size;
} UIFrame;

typedef struct {
    bool (*init)(void *ctx, int w, int h, const char *title);
    void (*poll_events)(void *ctx, bool *running);
    void (*destroy)(void *ctx);
    void (*draw)(void *ctx, const UIFrame *frame);
    void *ctx;
} UIBackend;

#endif
