/*
 ============================================================================
 Name        : moving_average.c
 Author      : Mihai Gabriel Babata
 Version     :
 Copyright   : NTUA Microprocessor Based Control
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <stdlib.h>
#include <stdio.h>
#include "filters.h"

void apply_moving_average(double* data, int size, int N, double* output) {
    if (N % 2 == 0 || N < 3) {
        fprintf(stderr, "Error: N must be an odd number greater than or equal to 3.\n");
        return;
    }

    int p = (N + 1) / 2;
    int q = p + 1;

    // inițializare: presupunem că output[0] = data[0]
    output[0] = data[0];

    for (int i = 1; i < size; i++) {
        int ip = i + p;
        int iq = i - q;

        float xp = (ip < size) ? data[ip] : 0.0f;
        float xq = (iq >= 0) ? data[iq] : 0.0f;

        output[i] = output[i - 1] + xp - xq;
    }
}
