/*
 * filters.h
 *
 *  Created on: May 24, 2025
 *      Author: Mihai Gabriel Babata
 */

#ifndef FILTERS_H_
#define FILTERS_H_


void apply_moving_average(double* data, int size, int N, double* output);
void apply_low_pass(double* data, int size, float cutoff_freq, float sampling_period, double* output);
void apply_high_pass(double* input, int size, float cutoff_freq, float sampling_period, double* output);
void apply_band_pass(double* input, int size, float low_cut, float high_cut, float sampling_period, double* output);
void apply_median_filter(double* input, int size, int N, double* output);


#endif /* FILTERS_H_ */
