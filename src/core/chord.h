#ifndef CHORD_H
#define CHORD_H

#include <stdbool.h>
#include <stdint.h>

/// @brief 
typedef struct {
    bool found;
    const char *root_name;
    const char *quality;
    const char *bass_name;
    // uint16_t bit_repr;
} Chord;


/// @brief Detects chord from chroma vector. 
/// @param chroma 12-element array representing intensity of each pitch class
/// @return Detected chord information, or  `.found = false` if no chord detected
Chord detect_chord(float *chroma);

#endif