/*
 ============================================================================
 Name        : high_pass.c
 Author      : Mihai Gabriel Babata
 Version     :
 Copyright   : NTUA Microprocessor Based Control
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include "filters.h"

#define PI 3.14159265358979323846f

void apply_high_pass(double* input, int size, float cutoff_freq, float sampling_period, double* output) {
    if (cutoff_freq <= 0 || sampling_period <= 0 || size < 2)
        return;

    float RC = 1.0f / (2.0f * PI * cutoff_freq);
    float alpha = RC / (RC + sampling_period);

    // Initialisation
    output[0] = input[0];  //first sample

    for (int i = 1; i < size; i++) {
        output[i] = alpha * (output[i - 1] + input[i] - input[i - 1]);
    }
}
