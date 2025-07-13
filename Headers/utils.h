/*
 * utils.h
 *
 *  Created on: May 24, 2025
 *      Author: mikhaelos
 */

#ifndef UTILS_H_
#define UTILS_H_

// Read data from file or stdin
double* read_signal_data(const char* source, int* size_out);
double* read_wav_file(const char* filename, int* num_samples);
void write_wav_file(const char* filename, const double* data, int num_samples, double sampling_period);
#endif /* UTILS_H_ */
