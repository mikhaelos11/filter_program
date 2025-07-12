/*
 ============================================================================
 Name        : median.c
 Author      : Mihai Gabriel Babata
 Version     :
 Copyright   : NTUA Microprocessor Based Control
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include "filters.h"
#include <stdlib.h>

int compare_floats(const void* a, const void* b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    return (fa > fb) - (fa < fb);
}

void apply_median_filter(float* input, int size, int N, float* output) {
    if (N <= 1 || N % 2 == 0 || size < N) return;

    int m = N / 2;
    float* window = malloc(N * sizeof(float));
    if (!window) return;

    for (int i = 0; i < size; i++) {
        int count = 0;
        for (int j = -m; j <= m; j++) {
            int idx = i + j;
            if (idx < 0)
                window[count++] = input[0];  // extrapolare capăt stânga
            else if (idx >= size)
                window[count++] = input[size - 1];  // extrapolare capăt dreapta
            else
                window[count++] = input[idx];
        }

        qsort(window, count, sizeof(float), compare_floats);
        output[i] = window[count / 2];
    }

    free(window);
}
