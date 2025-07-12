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
#endif /* UTILS_H_ */
