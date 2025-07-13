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
void apply_band_pass(const double* input, int size, float low_cut, float high_cut, float dt, double* output) {
    if (low_cut <= 0 || high_cut <= 0 || dt <= 0 || size < 2 || low_cut >= high_cut) return;

    // temporary buffer
    double* temp = malloc(size * sizeof(double));
    if (!temp) return;

    // === Step 1: High-Pass ===
    apply_high_pass(input, size, low_cut, dt, temp);
    
    // === Step 2: Low-Pass ===
    apply_low_pass(temp, size, high_cut, dt, output);

    free(temp);
}
