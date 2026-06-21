#include "utils/math.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "utils/logger/logger.h"

#define MIDI_A 69.0f
#define PITCH_HZ_A 440.0f

static const double PI = 3.14159265358979323846;

typedef struct {
    float re;
    float im;
} Complex;

/// @brief Converts frequency in Hz to MIDI note number.
/// @param freq Frequency in Hz
/// @return MIDI note number
float freq_to_midi(float freq) {
    return MIDI_A + 12.f * log2f(freq / PITCH_HZ_A);
}

void apply_hann_window(float *samples, int N) {
    for (int i = 0; i < N; i++) {
        float w = 0.5f * (1.0f - cosf(2.0f * (float)PI * i / (N - 1)));
        samples[i] *= w;
    }
}

void compute_chroma(float *magnitudes, int N, int sample_rate, float *chroma) {

    for (int i = 0; i < 12; i++) {
        chroma[i] = 0.0f;
    }

    float hz_per_bin = (float)sample_rate / (float)N;

    for (int k = 1; k < N / 2; k++) {
        float freq = (float)k * hz_per_bin;

        float midi = freq_to_midi(freq);

        // Find pitch class, i.e. notes across octaves.
        int pitch_class = ((int)roundf(midi)) % 12;

        chroma[pitch_class] += magnitudes[k];
    }

    // Normalize
    float mx = 0.0f;
    for (int i = 0; i < 12; i++) {
        if (chroma[i] > mx)
            mx = chroma[i];
    }
    if (mx > 0.0f) {
        for (int i = 0; i < 12; i++) {
            chroma[i] = remap(chroma[i], 0.0f, mx, 0.0f, 1.0f);
        }
    }
}

/// @brief Computes the Fast Fourier Transform of samples.
/// @param samples Input samples (real-valued)
/// @param N Number of samples
/// @return Pointer to the array of complex numbers representing the FFT
Complex *fft(Complex *samples, int N) {

    int m = N / 2;

    if (N <= 1) {
        return samples;
    };

    Complex *even = malloc(m * sizeof(Complex));
    Complex *odd  = malloc(m * sizeof(Complex));

    for (int i = 0; i < m; i++) {
        even[i] = samples[2 * i];
        odd[i]  = samples[2 * i + 1];
    }

    Complex *even_d = fft(even, m);
    Complex *odd_d  = fft(odd, m);

    Complex *out = malloc(N * sizeof(Complex));

    for (int k = 0; k < m; k++) {
        float wr = cosf(-2.0f * PI * k / N);
        float wi = sin(-2.0f * PI * k / N);

        float tr = wr * odd_d[k].re - wi * odd_d[k].im;
        float ti = wr * odd_d[k].im + wi * odd_d[k].re;

        out[k].re     = even_d[k].re + tr;
        out[k].im     = even_d[k].im + ti;
        out[k + m].re = even_d[k].re - tr;
        out[k + m].im = even_d[k].im - ti;
    }

    free(even);
    free(odd);
    return out;
}

void dsp_fft(float *samples, int N, float *magnitudes) {

    if (N == 0) {
        log_msg(LOG_ERROR, "Samples is empty.");
        return;
    }

    Complex *in = malloc(N * sizeof(Complex));

    for (int i = 0; i < N; i++) {
        in[i].im = 0.0f;
        in[i].re = samples[i];
    }

    Complex *out = fft(in, N);
    free(in);

    for (int k = 0; k < N / 2; k++) {
        magnitudes[k] = sqrt(out[k].im * out[k].im + out[k].re * out[k].re);
    }

    free(out);
}

void dft(float *samples, int N, float *amplitudes) {
    for (int k = 0; k < N / 2; k++) {
        float real = 0; // cosine comparison
        float imag = 0; // sine comparison

        for (int n = 0; n < N; n++) {

            // Full circle * frequency (Hz) * which sample / samples per sec
            float angle = 2 * PI * k * n / N;

            // Use both sin and cos representation of wave, phase problem.
            real += samples[n] * cosf(angle);
            imag += samples[n] * sinf(angle);
        }
        amplitudes[k] = sqrtf(real * real + imag * imag);
    }
}

float bin_to_hz(int k, int sample_rate, int N) {
    return (float)k * sample_rate / N;
}
