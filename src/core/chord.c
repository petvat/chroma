#include "chord.h"
#include "config/config.h"
#include "utils/logger/logger.h"
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static const char *PITCH_NAME[] = {"C",  "C#", "D",  "D#", "E",  "F",
                                   "F#", "G",  "G#", "A",  "A#", "B"};

static const float TEMPLATE_MAJ[12]  = {1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0};
static const float TEMPLATE_MIN[12]  = {1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0};
static const float TEMPLATE_MAJ7[12] = {1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1};
static const float TEMPLATE_MIN7[12] = {1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0};
static const float TEMPLATE_DOM7[12] = {1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0};
static const float TEMPLATE_DIM[12]  = {1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0};
static const float TEMPLATE_MIN7_ADD11_NO5[12]  = {1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0};

typedef struct {
    const float *templ;
    const char *quality;
} ChordTemplate;

static const ChordTemplate TEMPLATES[] = {
    {TEMPLATE_MAJ7, "maj7"}, {TEMPLATE_MIN7, "min7"}, {TEMPLATE_DOM7, "7"},
    {TEMPLATE_MAJ, ""},      {TEMPLATE_MIN, "m"},     {TEMPLATE_DIM, "dim"},
    {TEMPLATE_MIN7_ADD11_NO5, "add11no5"}
};

#define NUM_TEMPLATES (sizeof(TEMPLATES) / sizeof(TEMPLATES[0]))

#define MIN_SIMILARITY 0.64f

/// @brief Computes cosine similarity between vectors `a` and `b`
/// @param a
/// @param b
/// @param n length of vectors
/// @return
static float cosine_similarity(const float *a, const float *b, int n) {
    float dot = 0.0f, mag_a = 0.0f, mag_b = 0.0f;
    for (int i = 0; i < n; i++) {
        dot += a[i] * b[i];
        mag_a += a[i] * a[i];
        mag_b += b[i] * b[i];
    }

    if (mag_a <= 0.0f || mag_b <= 0.0f)
        return 0.0f;

    return dot / (sqrtf(mag_a) * sqrtf(mag_b));
}

/// @brief Rotate a root-relative template so its roots sits at pitch class `k`.
/// Each template has root of pitch class "0" (C).
/// @param src template to rotate
/// @param dst rotated template
/// @param k pitch class
static void rotate_template(const float *src, float *dst, int k) {
    for (int i = 0; i < 12; i++) {
        dst[(i + k) % 12] = src[i];
    }
}

Chord detect_chord(float *chroma) {
    Chord result = {0};

    float best_score = -1.0f;
    int best_root = -1, best_t = -1;
    float rotated[12];

    for (int t = 0; t < NUM_TEMPLATES; t++) {
        for (int k = 0; k < 12; k++) {
            rotate_template(TEMPLATES[t].templ, rotated, k);
            float score = cosine_similarity(rotated, chroma, 12);

            if (score > best_score) {
                best_root  = k;
                best_score = score;
                best_t     = t;
            }
        }
    }

    log_msg(LOG_DEBUG, "best match = %s%s (root=%s) similarity=%.4f\n",
            best_root >= 0 ? PITCH_NAME[best_root] : "?",
            best_t >= 0 ? TEMPLATES[best_t].quality : "",
            best_root >= 0 ? PITCH_NAME[best_root] : "?", best_score);

    if (best_score >= MIN_SIMILARITY && best_root >= 0) {
        result.found     = true;
        result.quality   = TEMPLATES[best_t].quality;
        result.root_name = PITCH_NAME[best_root];
    }

    return result;
}
