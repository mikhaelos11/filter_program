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

int compare_doubles(const void* a, const void* b) {
    double da = *(const double*)a;
    double db = *(const double*)b;
    return (da > db) - (da < db);
}

void apply_median_filter(const double* input, int size, int N, double* output) {
    if (N <= 1 || N % 2 == 0 || size < N) return;

    int m = N / 2;
    double* window = malloc(N * sizeof(double));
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

        qsort(window, count, sizeof(double), compare_doubles);
        output[i] = window[count / 2];
    }

    free(window);
}
