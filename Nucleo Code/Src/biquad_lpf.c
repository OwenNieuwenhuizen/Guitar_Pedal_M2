/*
 * biquad_lpf.c
 *
 *  Created on: Sep 27, 2026
 *      Author: owenn
 */

#include "biquad_lpf.h"

void biquad_lpf_init(BiquadLPF *lpf, float cutoff_freq, float sample_rate) {
    if (!lpf || sample_rate <= 0.0f || cutoff_freq <= 0.0f) return;

    /* Reset state variables */
    lpf->x1 = 0.0f;
    lpf->x2 = 0.0f;
    lpf->y1 = 0.0f;
    lpf->y2 = 0.0f;

    /* Compute standard 2nd-order Butterworth Low-Pass Filter coefficients */
    /* Q factor = 1/sqrt(2) approx 0.7071 for maximally flat passband */
    float Q = 0.7071067811865475f;
    float omega = 2.0f * (float)M_PI * cutoff_freq / sample_rate;
    float alpha = sinf(omega) / (2.0f * Q);
    float cos_w = cosf(omega);

    float a0_inv = 1.0f / (1.0f + alpha);

    lpf->b0 = ((1.0f - cos_w) / 2.0f) * a0_inv;
    lpf->b1 = (1.0f - cos_w) * a0_inv;
    lpf->b2 = ((1.0f - cos_w) / 2.0f) * a0_inv;
    lpf->a1 = (-2.0f * cos_w) * a0_inv;
    lpf->a2 = (1.0f - alpha) * a0_inv;
}

float biquad_lpf_process_sample(BiquadLPF *lpf, float sample) {
    if (!lpf) return sample;

    float x0 = sample;

    /* Direct Form I Difference Equation */
    float y0 = (lpf->b0 * x0) + (lpf->b1 * lpf->x1) + (lpf->b2 * lpf->x2)
               - (lpf->a1 * lpf->y1) - (lpf->a2 * lpf->y2);

    /* Shift sample history pipeline */
    lpf->x2 = lpf->x1;
    lpf->x1 = x0;
    lpf->y2 = lpf->y1;
    lpf->y1 = y0;

    return y0;
}
