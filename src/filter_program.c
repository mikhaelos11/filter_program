/*
 ============================================================================
 Name        : filter_program.c
 Author      : Mihai Gabriel Babata
 Version     :
 Copyright   : NTUA Microprocessor Based Control
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "../Headers/filters.h"
#include "../Headers/utils.h"


int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s FILTER_NAME [FILTER_PARAMS...] SAMPLING_PERIOD DATA_SOURCE\n", argv[0]);
        return 1;
    }

    const char* filter_name = argv[1];
    float sampling_period;
    char* endptr;

    // Ultimele două argumente: perioada de eșantionare și sursa de date
    sampling_period = strtof(argv[argc - 2], &endptr);
    if (*endptr != '\0' || sampling_period <= 0) {
        fprintf(stderr, "Error: Invalid sampling period.\n");
        return 1;
    }

    const char* data_source = argv[argc - 1];

    // Citim datele din fișier sau stdin
    int data_size = 0;
    double* input_data = NULL;
	if(strstr(data_source, ".wav") != NULL) {
		// Dacă sursa este un fișier WAV, folosim funcția specifică
		input_data = read_wav_file(data_source, &data_size);
		if (!input_data) {
			fprintf(stderr, "Error: Could not read WAV file '%s'.\n", data_source);
			return 1;
		}
	} else if (strcmp(data_source, "-") == 0) {
		// Dacă sursa este stdin
		input_data = read_signal_data("-", &data_size);
	} else {
		// Dacă sursa este un fișier text
	input_data = read_signal_data(data_source, &data_size);
	}
    if (!input_data) {
        fprintf(stderr, "Error: Could not read signal data.\n");
        return 1;
    }

    double* output_data = malloc(data_size * sizeof(double));
    if (!output_data) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        free(input_data);
        return 1;
    }
    // Selectăm filtrul în funcție de numele primit ca argument
	if (strcmp(filter_name, "MovingAverage") == 0) 
	{
		if (argc != 5) 
		{
            fprintf(stderr, "Error: MovingAverage requires 1 parameter (N).\n");
            free(input_data);
            free(output_data);
            return 1;
		} 
	errno = 0;
        long N_long = strtol(argv[2], &endptr, 10);
        if (errno != 0 || *endptr != '\0' || N_long <= 0 || N_long > INT_MAX) {
            fprintf(stderr, "Error: N must be a valid positive integer.\n");
            free(input_data);
            free(output_data);
            return 1;
        }
        // N = the length (order) of the filter
        int N = (int)N_long; 
        if (N %2 == 0)
        {
			fprintf(stderr, "Use an odd order for Moving Average filter.\n");
		    free(input_data);
    		free(output_data);
        	return 1;
		}
        apply_moving_average(input_data, data_size, N, output_data);
	}
	else if (strcmp(filter_name, "Median") == 0)
	{
	    if (argc != 5) {
	        fprintf(stderr, "Error: Median requires 1 parameter (odd N).\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }

	    long N_long = strtol(argv[2], &endptr, 10);
	    if (*endptr != '\0' || N_long <= 1 || N_long % 2 == 0) {
	        fprintf(stderr, "Error: N must be an odd integer > 1.\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }

	    int N = (int)N_long;
	    apply_median_filter(input_data, data_size, N, output_data);
	}

	else if (strcmp(filter_name, "LowPass") == 0)
	{
	    if (argc != 5) {
	        fprintf(stderr, "Error: LowPass requires 1 parameter (cutoff_freq).\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }

	    float cutoff_freq = strtof(argv[2], &endptr);
	    if (*endptr != '\0' || cutoff_freq <= 0) {
	        fprintf(stderr, "Error: Invalid cutoff frequency for LowPass.\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }
	    apply_low_pass(input_data, data_size, cutoff_freq, sampling_period, output_data);
	}
	else if (strcmp(filter_name, "Bandpass") == 0)
	{
	    if (argc != 6) {
	        fprintf(stderr, "Error: Bandpass requires 2 parameters (low_cut high_cut).\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }

	    float low_cut = strtof(argv[2], &endptr);
	    if (*endptr != '\0' || low_cut <= 0) {
	        fprintf(stderr, "Error: Invalid low_cut frequency.\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }

	    float high_cut = strtof(argv[3], &endptr);
	    if (*endptr != '\0' || high_cut <= 0 || high_cut <= low_cut) {
	        fprintf(stderr, "Error: Invalid high_cut frequency.\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }

	    apply_band_pass(input_data, data_size, low_cut, high_cut, sampling_period, output_data);
	}

	else if (strcmp(filter_name, "HighPass") == 0)
	{
	    if (argc != 5) {
	        fprintf(stderr, "Error: HighPass requires 1 parameter (cutoff_freq).\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }

	    float cutoff_freq = strtof(argv[2], &endptr);
	    if (*endptr != '\0' || cutoff_freq <= 0) {
	        fprintf(stderr, "Error: Invalid cutoff frequency for HighPass.\n");
	        free(input_data);
	        free(output_data);
	        return 1;
	    }

	    apply_high_pass(input_data, data_size, cutoff_freq, sampling_period, output_data);
	}
	else if (strcmp(filter_name, "LMS") == 0) {
		if (argc != 8) {
			fprintf(stderr, "Usage: %s LMS mu order noise_file period data_file\n", argv[0]);
			free(input_data);
			free(output_data);
			return 1;
		}
		char* endptr;
		double mu = strtod(argv[2], &endptr);
		if (*endptr != '\0' || mu <= 0) {
			fprintf(stderr, "Error: Invalid mu parameter.\n");
			free(input_data);
			free(output_data);
			return 1;
		}

		long order_long = strtol(argv[3], &endptr, 10);
		if (*endptr != '\0' || order_long <= 0) {
			fprintf(stderr, "Error: Invalid order parameter.\n");
			free(input_data);
			free(output_data);
			return 1;
		}
		int order = (int)order_long;

		const char* noise_file = argv[4];
		int noise_size = 0;
		double* noise_data = NULL;

		if (strstr(noise_file, ".wav") != NULL) {
			noise_data = read_wav_file(noise_file, &noise_size);
		} else {
			noise_data = read_signal_data(noise_file, &noise_size);
		}

		if (!noise_data) {
			fprintf(stderr, "Error: Could not read noise data.\n");
			free(input_data);
			free(output_data);
			return 1;
		}

		if (noise_size != data_size) {
			fprintf(stderr, "Error: Noise and signal must have same length.\n");
			free(input_data);
			free(noise_data);
			free(output_data);
			return 1;
		}

		apply_lms_filter(input_data, noise_data, data_size, mu, order, output_data);

		free(noise_data);
	}
	else if (strcmp(filter_name, "FFT") == 0) {
		if (argc != 5) {
			fprintf(stderr, "Usage: %s FFT period data_file\n", argv[0]);
			free(input_data);
			free(output_data);
			return 1;
		}

		apply_fft_spectrum(input_data, data_size, output_data);

		// Afișăm spectrul direct
		for (int i = 0; i < data_size; i++) {
			printf("%.6f\n", output_data[i]);
		}
	}

	else 
	{
        fprintf(stderr, "Error: Unsupported filter '%s'.\n", filter_name);
        free(input_data);
        free(output_data);
        return 1;
	}

	//Daca fisierul de intrare este .wav, scriem rezultatul in fisierul de iesire
	// Afișăm rezultatul la stdout
    if (strstr(data_source, ".wav") != NULL) 
	{
    write_wav_file("output.wav", output_data, data_size, sampling_period);
    printf("Filtered WAV saved as output.wav\n");
	} 
	else {
    	for (int i = 0; i < data_size; i++) 
		{
        	printf("%.6f\n", output_data[i]);
    }

    free(input_data);
    free(output_data);
	return 0;
	}
}
