/*
 ============================================================================
 Name        : low_pass.c
 Author      : Mihai Gabriel Babata
 Version     :
 Copyright   : NTUA Microprocessor Based Control
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include "filters.h"
#include <stdio.h>

#define PI 3.14159265358979323846f

// y[i] = alpha * x[i] + (1 - alpha) * y[i-1]
void apply_low_pass(double* data, int size, float cutoff_freq, float sampling_period, double* output)
	{
    if (cutoff_freq <= 0 || sampling_period <= 0) return;

    float RC = 1.0f / (2.0f * PI * cutoff_freq);
    float alpha = sampling_period / (RC + sampling_period);

    // Inițializare: y[0] = x[0]
    output[0] = data[0];

    printf("DEBUG: alpha=%.5f, input[0]=%.2f\n", alpha, data[0]);


    for (int i = 1; i < size; i++)
    {
        output[i] = alpha * data[i] + (1.0f - alpha) * output[i - 1];
    }
}
