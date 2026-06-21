
#ifndef PLATFORM_H
#define PLATFORM_H
#include <audio/audio.h>
#include <core/ringbuffer.h>
#include <ui/ui.h>

/// @brief Represents the platform the application is running on. Contains
/// backend implementations for audio and UI.
typedef struct {
    AudioBackend audio;
    UIBackend ui;
    RingBuffer *audioBuffer;
} Platform;

// TODO: Remove buffer_size

/// @brief Allocates a Platform. 
/// @param rbuffer_size Size of ring buffer for audio samples.
/// @param sample_rate Sample rate for audio recording.
/// @note Caller must call `platform_destroy` to free
/// resources.
/// @return
Platform platform_create(int rbuffer_size, int sample_rate);

/// @brief Starts the main loop of the platform. This will block until exiting
/// the application.
/// @param p
void platform_run(Platform *p);

/// @brief Frees resources allocated by `platform_create`.
/// @param p
void platform_destroy(Platform *p);

#endif