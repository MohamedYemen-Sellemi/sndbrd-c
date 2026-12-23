#ifndef DECODER_H
#define DECODER_H

#include <stdint.h>
#include <stddef.h>

#define AUDIO_SAMPLE_RATE 48000
#define AUDIO_CHANNELS 2

typedef struct AudioDecoder AudioDecoder;

AudioDecoder *decoder_open(const char *file_path);
size_t decoder_read_frames(AudioDecoder *dec, int16_t *buffer, size_t max_frames);
void decoder_close(AudioDecoder *dec);

#endif