/*
 ============================================================================
 Name        : band_pass.c
 Author      : Mihai Gabriel Babata
 Version     :
 Copyright   : NTUA Microprocessor Based Control
 Description : Hello World in C, Ansi-style
 ============================================================================
 */
#include "filters.h"
#include <stdlib.h>  // for malloc/free
#define PI 3.14159265358979323846f

// BPF = LPF( HPF(x) )
void apply_band_pass(double* input, int size, float low_cut, float high_cut, float dt, double* output) {
    if (low_cut <= 0 || high_cut <= 0 || dt <= 0 || size < 2 || low_cut >= high_cut) return;

    // temporarly buffer
    double* temp = malloc(size * sizeof(double));
    if (!temp) return;

    // === Step 1: High-Pass ===
    float RC1 = 1.0f / (2.0f * PI * low_cut);
    float alpha1 = RC1 / (RC1 + dt);
    temp[0] = input[0];
    for (int i = 1; i < size; i++) {
        temp[i] = alpha1 * (temp[i - 1] + input[i] - input[i - 1]);
    }

    // === Step 2: Low-Pass ===
    float RC2 = 1.0f / (2.0f * PI * high_cut);
    float alpha2 = dt / (RC2 + dt);
    output[0] = temp[0];
    for (int i = 1; i < size; i++) {
        output[i] = alpha2 * temp[i] + (1.0f - alpha2) * output[i - 1];
    }

    free(temp);
}
