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

void apply_moving_average(const double* data, int size, int N, double* output) {
    if (N % 2 == 0 || N < 3) {
        fprintf(stderr, "Error: N must be an odd number greater than or equal to 3.\n");
        return;
    }

    int p = (N + 1) / 2;
    int q = p + 1;

    // inițializare: presupunem că output[0] = data[0]
    output[0] = data[0];

    output[0] = data[0]; // simplu la început
    for (int i = 1; i < size; i++) {
        if (i - 1 >= 0 && i + p < size && i - q >= 0)
            output[i] = output[i - 1] + data[i + p] - data[i - q];
        else
            output[i] = data[i]; // fallback pentru margini
    }
}
