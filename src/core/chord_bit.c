// #include "chord.h"
// #include "utils/bitw_ops.h"
// #include "config/config.h"
// #include <math.h>
// #include <stdbool.h>
// #include <stdint.h>
// #include <stdio.h>

// /*
//  * ----- Pitch-class bit convention ------------------------
//  * Templates are written for an unrotated root of C (pitch class 0)
//  *
//  *
//  */

// #define IV(i) (1u << (i))

// static const char *PITCH_NAME[] = {"C",  "C#", "D",  "D#", "E",  "F",
//                                    "F#", "G",  "G#", "A",  "A#", "B"};

// static const uint16_t MAJ_MASK  = IV(0) | IV(4) | IV(7);
// static const uint16_t MAJ7_MASK = IV(0) | IV(4) | IV(7) | IV(11);
// static const uint16_t DOM7_MASK = IV(0) | IV(4) | IV(7) | IV(10);
// static const uint16_t MIN7_MASK = IV(0) | IV(3) | IV(7) | IV(10);
// static const uint16_t MIN_MASK  = IV(0) | IV(3) | IV(7);
// static const uint16_t DIM_MASK  = IV(0) | IV(3) | IV(6);

// typedef struct {
//     uint16_t mask;
//     const char *quality;
// } ChordTemplate;

// static const ChordTemplate TEMPLATES[] = {
//     {MAJ7_MASK, "maj7"}, {MIN7_MASK, "min7"}, {DOM7_MASK, "7"},
//     {MAJ_MASK, ""},   {MIN_MASK, "m"},   {DIM_MASK, "dim"},

// };

// #define NUM_TEMPLATES (sizeof(TEMPLATES) / sizeof(TEMPLATES[0]))


// // TODO: Compare directly with popcount. Should work.
// static int best_rotation(int a, int mask, int *best_k) {
//     int best_score = -1000;
//     for (int k = 0; k < 12; k++) {
//         int rotated = rotl(mask, 12, k);
//         int matched = popcount(a & rotated);

//         // The bits rotated is missing
//         int missing = popcount(a & ~rotated & 0xFFF); // 0xFFF = 12 bits

//         // The bits rotated has extra
//         int extra = popcount(~a & rotated & 0xFFF);

//         int score_k = matched - missing - extra;

//         if (score_k > best_score) {
//             best_score = score_k;
//             *best_k    = k;
//         }
//         if (score_k == popcount(a)) {
//             return best_score; // Early
//         }
//     }
//     return best_score;
// }


// Chord detect_chord(float *chroma) {
//     Chord result = {0};

//     float ch_mx    = 0.0f;
//     float ch_thres = 0.9f;

//     for (int p = 0; p < 12; p++) {
//         if (chroma[p] > ch_mx) {
//             printf("CH: %d with value %f\n ", p, chroma[p]);
//             ch_mx = chroma[p];
//         }
//     }

//     printf("CHROMA MAX: %f\n", ch_mx);

//     if (ch_mx <= NOISE_FLOOR) {
//         printf("DEBUG: Noise - ignored.\n");
//         return result;

//     }

//     int bit_repr = 0;
//     for (int p = 0; p < 12; p++) {
//         if (chroma[p] > ch_thres * ch_mx)
//             bit_repr |= (1 << p);
//     }

//     printf("BIT REPR: %d\n", bit_repr);
//     int best_score = -1000, best_t = -1, best_k = -1;
//     for (int t = 0; t < NUM_TEMPLATES; t++) {
//         int k;
//         int score = best_rotation(bit_repr, TEMPLATES[t].mask, &k);

//         if (score > best_score) {
//             best_t     = t;
//             best_k     = k;
//             best_score = score;
//         }

//         // if (mask_match(bit_repr, MASKS[m])) {
//         //     int root = floor(MASKS[m] | 0) / log2(2);

//         //     return (Chord){.type_mask = bit_repr,
//         //                    .root_name = PITCH_NAME[root]};
//         // }
//     }

//     if (best_score > 0 && best_t >= 0) {
//         result.found = true, result.bit_repr = bit_repr;
//         result.quality   = TEMPLATES[best_t].quality;
//         result.root_name = PITCH_NAME[best_k];
//     }
//     return result;
// }
