/*
 ============================================================================
 Name        : utils.c
 Author      : Mihai Gabriel Babata
 Version     :
 Copyright   : NTUA Microprocessor Based Control
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sndfile.h>
#include "../Headers/utils.h"

#define MAX_LINE_LENGTH 100
#define INITIAL_CAPACITY 128

double* read_signal_data(const char* source, int* size_out) {
    FILE* file = NULL;
    if (strcmp(source, "-") == 0)
    {
        file = stdin;
    }
    else {
        file = fopen(source, "r");
        if (!file) {
            fprintf(stderr, "Error: cannot open file '%s'.\n", source);
            return NULL;
        }
    }

    int capacity = INITIAL_CAPACITY;
    double* data = malloc(capacity * sizeof(double));
    if (!data) return NULL;

    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        double value;
        if (sscanf(line, "%lf", &value) == 1) {
            if (count >= capacity) {
                capacity *= 2;
                double* temp = realloc(data, capacity * sizeof(double));
                if (!temp) {
                    free(data);
                    return NULL;
                }
                data = temp;
            }
            data[count++] = value;
        }
    }

    if (file != stdin) {
        fclose(file);
    }

    *size_out = count;
    return data;
}
double* read_wav_file(const char* filename, int* num_samples) {
    SF_INFO sfinfo;
    SNDFILE* file = sf_open(filename, SFM_READ, &sfinfo);
    if (!file) {
        fprintf(stderr, "Error: cannot open WAV file '%s'.\n", filename);
        return NULL;
    }

    if (sfinfo.channels != 1) {
        fprintf(stderr, "Error: only mono WAV files are supported.\n");
        sf_close(file);
        return NULL;
    }

    double* data = malloc(sfinfo.frames * sizeof(double));
    if (!data) {
        sf_close(file);
        return NULL;
    }

    sf_count_t read_count = sf_readf_double(file, data, sfinfo.frames);
    if (read_count < 0) {
        fprintf(stderr, "Error reading WAV file '%s': %s\n", filename, sf_strerror(file));
        free(data);
        sf_close(file);
        return NULL;
    }

    *num_samples = (int)read_count;
    sf_close(file);
    return data;
}
void write_wav_file(const char* filename, const double* data, int num_samples, double sampling_period) {
    SF_INFO sfinfo;
    sfinfo.frames = num_samples;
    //sfinfo.samplerate = (int)(1.0 / sampling_period);
    sfinfo.samplerate = 44100; // Set a default sample rate, adjust as needed
    sfinfo.channels = 1;
    sfinfo.format = SF_FORMAT_WAV | SF_FORMAT_PCM_16;

    SNDFILE* file = sf_open(filename, SFM_WRITE, &sfinfo);
    if (!file) {
        fprintf(stderr, "Error opening output WAV file: %s\n", filename);
        return;
    }

    float* buffer = malloc(num_samples * sizeof(float));
    for (int i = 0; i < num_samples; i++) {
        buffer[i] = (float)data[i];
        if (buffer[i] > 1.0f) buffer[i] = 1.0f;
        if (buffer[i] < -1.0f) buffer[i] = -1.0f;
    }

    sf_write_float(file, buffer, num_samples);
    sf_close(file);
    free(buffer);
}