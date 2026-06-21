#ifndef DSP_H
#define DSP_H


/// @brief Computes the Fast Fourier Transform of samples.
/// @param samples Input samples (real-valued)
/// @param N Number of samples
/// @param magnitudes Output array for FFT magnitudes
void dsp_fft(float *samples, int N, float *magnitudes);


/// @brief Computes chroma vector from FFT magnitudes. The chroma vector is a
/// 12-element array where each element corresponds to the intensity of a pitch
/// class (C, C#, D, ..., B) regardless of octave.
/// @param magnitudes FFT magnitudes
/// @param N Number of FFT bins
/// @param sample_rate Recording sample rate
/// @param chroma Pointer to result chroma
void compute_chroma(float *magnitudes, int N, int sample_rate, float *chroma);

void apply_hann_window(float *samples, int N);

#endif