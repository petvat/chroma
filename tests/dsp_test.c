#include "core/dsp.h"
#include "unity.h"
#include "unity_fixture.h"
#include <stdint.h>
#include <stdio.h>

#define TEST_NUM_SAMPLES 32

static const float test_sinusoid_32[TEST_NUM_SAMPLES] = {
    0.000000f,  0.195090f,  0.382683f,  0.555570f,  0.707107f,  0.831470f,
    0.923880f,  0.980785f,  1.000000f,  0.980785f,  0.923880f,  0.831470f,
    0.707107f,  0.555570f,  0.382683f,  0.195090f,  0.000000f,  -0.195090f,
    -0.382683f, -0.555570f, -0.707107f, -0.831470f, -0.923880f, -0.980785f,
    -1.000000f, -0.980785f, -0.923880f, -0.831470f, -0.707107f, -0.555570f,
    -0.382683f, -0.195090f};

// Test signal: sum of 5 sine waves at frequencies 1, 3, 5, 7, 11 Hz
// Sample rate is 32 Hz, so that hz_per_bin = sample_rate / N = 1.0f
// Follows: bin index == frequency in Hz
static float test_signal_5sine[TEST_NUM_SAMPLES] = {
    0.00000000f,  0.67887701f,  0.33784928f,  0.21901331f,  0.14142136f,
    -0.07588808f, 0.29301513f,  0.21307316f,  -0.20000000f, 0.21307316f,
    0.29301513f,  -0.07588808f, 0.14142136f,  0.21901331f,  0.33784928f,
    0.67887701f,  0.00000000f,  -0.67887701f, -0.33784928f, -0.21901331f,
    -0.14142136f, 0.07588808f,  -0.29301513f, -0.21307316f, 0.20000000f,
    -0.21307316f, -0.29301513f, 0.07588808f,  -0.14142136f, -0.21901331f,
    -0.33784928f, -0.67887701f};

TEST_GROUP(dsp);

TEST_SETUP(dsp) {}
TEST_TEAR_DOWN(dsp) {}

/// @brief Test if `dsp_fft` returns a frequency domain where frequency of sine
/// wave is dominating.
TEST(dsp, test_sine_wave_peaks_at_1) {
    float mag[TEST_NUM_SAMPLES / 2];
    dsp_fft((float *)test_sinusoid_32, TEST_NUM_SAMPLES, mag);

    float total_energy = 0.0f;

    float expected_peak_energy = mag[1];

    for (int i = 0; i < TEST_NUM_SAMPLES / 2; i++) {
        total_energy += mag[i];
    }

    // How much of the signal constitutes mag[1];
    float domination_ratio = expected_peak_energy / total_energy;

    float tol = 0.9;

    TEST_ASSERT_TRUE(domination_ratio > tol);
}

/// @brief Test if `dsp_fft` correctly identifies:
/// magnitudes[1]  -> dominant peak (1 Hz component)
/// magnitudes[3]  -> dominant peak (3 Hz component)
/// magnitudes[5]  -> dominant peak (5 Hz component)
/// magnitudes[7]  -> dominant peak (7 Hz component)
/// magnitudes[11] -> dominant peak (11 Hz component)
/// all other bins (0,2,4,6,8,9,10,12,13,14,15) -> near zero
TEST(dsp, test_5sine) {
    float mag[TEST_NUM_SAMPLES / 2];
    dsp_fft((float *)test_signal_5sine, TEST_NUM_SAMPLES, mag);

    float tol = 0.01f;

    int peak_bins_idxs[] = {1, 3, 5, 7, 11};
    int zero_bins_idxs[] = {0, 2, 4, 6, 8, 9, 10, 12, 13, 14, 15};

    for (int i = 0; i < 5; i++) {
        TEST_ASSERT_FLOAT_WITHIN(tol, 3.2f, mag[peak_bins_idxs[i]]);
    }

    for (int i = 0; i < 11; i++) {
        TEST_ASSERT_FLOAT_WITHIN(tol, 0.0f, mag[zero_bins_idxs[i]]);
    }
}

// static void test_fft_sinusoid(void) {

//     printf("FFT magnitudes: ");
//     for (int i = 0; i < NUM_SAMPLES / 2; i++) {
//         printf("%f ", magnitudes[i]);
//     }
//     printf("\n");
// }

// static void test_compute_chroma() {
//     float magnitudes[NUM_SAMPLES / 2];
//     dsp_fft((float *)sinusoid_32, NUM_SAMPLES, magnitudes);
//     float chroma[12];
//     compute_chroma(magnitudes, 16, 44100, chroma);
//     printf("Chroma vector: ");
//     for (int i = 0; i < 12; i++) {
//         printf("%f ", chroma[i]);
//     }
//     printf("\n");
// }

// int main(void) {
//     test_fft_sinusoid();
//     test_compute_chroma();
//     return 0;
// }