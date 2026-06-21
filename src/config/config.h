#ifndef CONFIG_H
#define CONFIG_H
#include "utils/logger/logger.h"


/* 
 * All constants prefixed with `c_`. 
 */

/////////////////////
// AUDIO
/////////////////////

// Sample rate in Hz
#define c_SAMPLE_RATE 44100

// Number of samples for processing. This equals 2 audio callbacks
#define c_NUM_SAMPLES 4096

// Backend audio buffer size
#define c_BACKEND_AUDIO_BUFFER_SIZE 2048

// Size of ring buffer. It equals 8 call backs, meaning that 8 callbacks can be
// written to it before the the buffer starts overwriting unread audio data
#define c_AUDIO_RING_BUFFER_SIZE 8912

// Lowest signal strength before the signal is treated as noise during
// processing
#define c_NOISE_FLOOR 0.1f

/////////////////////
// UI
/////////////////////
#define c_VH 600
#define c_VW 800

////////////////////
// LOGGER
////////////////////

// Private copy each file
static const LogLevel LOG_LVL = LOG_DEBUG;

#endif