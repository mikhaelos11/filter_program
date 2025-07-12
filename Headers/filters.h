/*
 * filters.h
 *
 *  Created on: May 24, 2025
 *      Author: Mihai Gabriel Babata
 */

#ifndef FILTERS_H_
#define FILTERS_H_


void apply_moving_average(float* data, int size, int N, float* output);
void apply_low_pass(float* data, int size, float cutoff_freq, float sampling_period, float* output);
void apply_high_pass(float* input, int size, float cutoff_freq, float sampling_period, float* output);
void apply_band_pass(float* input, int size, float low_cut, float high_cut, float sampling_period, float* output);
void apply_median_filter(float* input, int size, int N, float* output);


#endif /* FILTERS_H_ */
