#include "filters.h"
#include <stdio.h>
#include <stdlib.h>


void apply_lms_filter(const double* input, double* noise, int size, double mu, int order, double* output) {
    if (size <= 0 || order <= 0 || mu <= 0) {
        fprintf(stderr, "Error: Invalid parameters for LMS filter.\n");
        return;
    }

    double* w = calloc(order, sizeof(double)); // coeficienții adaptivi
    double* buffer = calloc(order, sizeof(double));

    for (int i = 0; i < size; i++) {
        // shift buffer
        for (int j = order - 1; j > 0; j--)
            buffer[j] = buffer[j - 1];
        buffer[0] = noise[i];

        // compute filter output
        double y = 0.0;
        for (int j = 0; j < order; j++)
            y += w[j] * buffer[j];

        double e = input[i] - y; // eroare

        // update weights
        for (int j = 0; j < order; j++)
            w[j] += 2 * mu * e * buffer[j];

        output[i] = e; // output filtrat
    }

    free(w);
    free(buffer);
}