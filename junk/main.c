#include <stdio.h>
#include <stdbool.h>
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#define DEVICE_FORMAT ma_format_f32
#define DEVICE_CHANNELS 2
#define DEVICE_SAMPLE_RATE 48000
#define FREQUENCY 200

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    ma_waveform* pWave;
    MA_ASSERT(pDevice->playback.channels == DEVICE_CHANNELS);
    pWave = (ma_waveform*)pDevice->pUserData;
    MA_ASSERT(pWave != NULL);
    ma_waveform_read_pcm_frames(pWave, pOutput, frameCount, NULL);
    (void)pInput;
}

int main() {
    printf("---- Wave player ----\n\n");

    ma_waveform wave;
    ma_device_config deviceConfig;
    ma_device device;
    ma_waveform_config waveConfig;

    deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format    = DEVICE_FORMAT;
    deviceConfig.playback.channels  = DEVICE_CHANNELS;
    deviceConfig.sampleRate         = DEVICE_SAMPLE_RATE;
    deviceConfig.dataCallback       = data_callback;
    deviceConfig.pUserData          = &wave;

    if (ma_device_init(NULL, &deviceConfig,&device) != MA_SUCCESS) {
        printf("Failed to open playback device.\n");
        return -4;
    }

    printf("Device name: %s\n", device.playback.name);

    waveConfig = ma_waveform_config_init(device.playback.format, device.playback.channels, device.sampleRate, ma_waveform_type_sine, 1, FREQUENCY);
    ma_waveform_init(&waveConfig, &wave);

    bool playing = false;
    if (ma_device_start(&device) != MA_SUCCESS) {
        printf("Failed to start playback device.\n");
        ma_device_uninit(&device);
        return -5;
    } else {
        playing = true;
    }

    int frequency = FREQUENCY;
    printf("playing a sine at %d Hz!\n", frequency);

    while (playing) {
        char c = getchar();
        if (c == 'h') {
            frequency += 10;
            printf("playing a sine at %d Hz!\n", frequency);
            ma_waveform_set_frequency(&wave, frequency);
            continue;
        } else if (c == 'l') {
            frequency -= 10;
            printf("playing a sine at %d Hz!\n", frequency);
            ma_waveform_set_frequency(&wave, frequency);
            continue;
        } else if (c == 'q') {
            playing = false;
            break;
        }
    }

    ma_device_uninit(&device);

    return 0;
}
