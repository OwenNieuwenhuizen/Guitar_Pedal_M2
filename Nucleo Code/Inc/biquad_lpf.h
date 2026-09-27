/*
 * biquad_lpf.h
 *
 *  Created on: Sep 27, 2026
 *      Author: owenn
 */

#ifndef BIQUAD_LPF_H_
#define BIQUAD_LPF_H_

#include <math.h>
#include <stdint.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

typedef struct {
    float b0, b1, b2; /* Feedforward coefficients */
    float a1, a2;     /* Feedback coefficients    */
    float x1, x2;     /* Input delay line states  */
    float y1, y2;     /* Output delay line states */
} BiquadLPF;

/**
 * @brief Initializes/recomputes Biquad LPF coefficients (2nd-order Butterworth).
 * @param lpf Pointer to BiquadLPF struct
 * @param cutoff_freq Cutoff frequency in Hz (e.g. 5000.0f)
 * @param sample_rate Sampling rate in Hz (e.g. 48000.0f)
 */
void biquad_lpf_init(BiquadLPF *lpf, float cutoff_freq, float sample_rate);

/**
 * @brief Processes a single float sample through Direct Form I Biquad structure.
 * @param lpf Pointer to BiquadLPF struct
 * @param sample Input float sample (-1.0f to +1.0f)
 * @return Filtered float sample
 */
float biquad_lpf_process_sample(BiquadLPF *lpf, float sample);

#endif /* BIQUAD_LPF_H_ */
