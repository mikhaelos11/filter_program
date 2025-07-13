/*
 * filters.h
 *
 *  Created on: May 24, 2025
 *      Author: Mihai Gabriel Babata
 */

#ifndef FILTERS_H_
#define FILTERS_H_


#ifdef __cplusplus
extern "C" {
#endif

void apply_moving_average(const double* data, int size, int N, double* output);
void apply_low_pass(const double* data, int size, double cutoff_freq, double sampling_period, double* output);
void apply_high_pass(const double* input, int size, double cutoff_freq, double sampling_period, double* output);
void apply_band_pass(const double* input, int size, float low_cut, float high_cut, float sampling_period, double* output);
void apply_median_filter(const double* input, int size, int N, double* output);
void apply_fft_spectrum(const double* input, int size, double* spectrum);
void apply_lms_filter(const double* input, double* noise, int size, double mu, int order, double* output);
void apply_eqalizer(const double* input, int size, double* bands, int num_bands, double* output);

#ifdef __cplusplus
}
#endif

#endif /* FILTERS_H_ */
