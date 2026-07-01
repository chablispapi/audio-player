#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define STB_HEXWAVE_IMPLEMENTATION
#include "thirdparty/stb_hexwave.h"
#include "thirdparty/wav.h"

#define FREQUENCY   1000.0
#define SAMPLE_RATE 44100.0
#define NUM_SAMPLES 44100
#define CHANNELS    1
#define SECONDS     1

double* naive_sawtooth(double freq, double sample_rate) {
    double phase = 0.0;
    double phase_incr = freq / sample_rate;
    double* output = malloc(sizeof(double)*NUM_SAMPLES*CHANNELS*SECONDS);

    for (int i = 0; i < NUM_SAMPLES*CHANNELS*SECONDS; i++) {
        output[i] = phase * 2.0 - 1.0;
        phase += phase_incr;
        if (phase >= 1.0) phase -= 1.0;
    }
    return output;
}

int16_t* double_to_int16(double* input, int n) {
    int16_t* output = malloc(n*sizeof(int16_t));
    for (int i = 0; i < n; i++) {
        double clamped = input[i];
        if (clamped > 1.0) clamped = 1.0;
        if (clamped < -1.0) clamped = -1.0;
        output[i] = (int16_t)(clamped*32767.0);
    }
    return output;
}

int16_t* float_to_int16(float* input, int n) {
    int16_t* output = malloc(n*sizeof(int16_t));
    for (int i = 0; i < n; i++) {
        float clamped = input[i];
        if (clamped > 1.0) clamped = 1.0;
        if (clamped < -1.0) clamped = -1.0;
        output[i] = (int16_t)(clamped*32767.0);
    }
    return output;
}

int main() {
    printf("\n--- Music renderer ---\n");
    FILE *file = fopen("waves.wav", "wb");
    FILE *file2 = fopen("cleaner-waves.wav", "wb");
    if (!file || !file2) {
        perror("fopen");
        return 1;
    }
    int n = NUM_SAMPLES*CHANNELS*SECONDS;
    
    hexwave_init(32,16,NULL);
    HexWave *osc = malloc(sizeof(*osc));

    printf("Generating waveform\n");
    int reflect_flag = 1;
    int peak_time = 0;
    int half_height = 0;
    int zero_wait = 0;
    hexwave_create(osc, reflect_flag, peak_time, half_height, zero_wait);

    float out[NUM_SAMPLES*CHANNELS*SECONDS];
    float osc_freq = FREQUENCY/SAMPLE_RATE;
    hexwave_generate_samples(out, NUM_SAMPLES, osc, osc_freq); 
    
    double *buf = naive_sawtooth(FREQUENCY, SAMPLE_RATE);
    if (buf) {
        int16_t* sound = double_to_int16(buf, n);
        write_wav_header(file, CHANNELS, SAMPLE_RATE, sizeof(int16_t), n);
        wav_sample_t sample = {
            CHANNELS,
            sizeof(int16_t),
            n*sizeof(int16_t),
            sound
        };
        write_wav_sample(file, &sample);
        printf("Waveform 1 written to file\n");
        free(sound);

    }

    int16_t* sound2 = float_to_int16(out, n);
    write_wav_header(file2, CHANNELS, SAMPLE_RATE, sizeof(int16_t), n);
    wav_sample_t sample2 = {
        CHANNELS,
        sizeof(int16_t),
        n*sizeof(int16_t),
        sound2
    };
    write_wav_sample(file2, &sample2);
    printf("Waveform 2 written to file\n");
    free(sound2);

    printf("closing files\n");
    fclose(file);
    fclose(file2);
    free(buf);
    free(osc);
    hexwave_shutdown(NULL);
    return 0;
}
