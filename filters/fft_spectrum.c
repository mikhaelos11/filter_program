#include "filters.h"
#include <math.h>
#define PI 3.14159265358979323846f


void apply_fft_spectrum(const double* input, int size, double* spectrum) {
    for (int k = 0; k < size; k++) {
        double real = 0.0;
        double imag = 0.0;
        for (int n = 0; n < size; n++) {
            double angle = 2.0 * PI * k * n / size;
            real += input[n] * cos(angle);
            imag -= input[n] * sin(angle);
        }
        spectrum[k] = sqrt(real*real + imag*imag) / size;
    }
}
