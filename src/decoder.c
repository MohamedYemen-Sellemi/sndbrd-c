#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_ENGINE
#define MA_NO_THREADING

#include "miniaudio.h"
#include "decoder.h"
#include <stdlib.h>
#include <stdio.h>

struct AudioDecoder
{
  ma_decoder inner;
};

AudioDecoder *decoder_open(const char *file_path)
{
  AudioDecoder *dec = malloc(sizeof(AudioDecoder));
  if (!dec)
  {
    return NULL;
  }

  ma_decoder_config config = ma_decoder_config_init(ma_format_s16, AUDIO_CHANNELS, AUDIO_SAMPLE_RATE);
  if (ma_decoder_init_file(file_path, &config, &dec -> inner) != MA_SUCCESS)
  {
    fprintf(stderr, "failed to open %s using ma_decoder_init_file\n", file_path);
    free(dec);
    return NULL;
  }

  return dec;
}

size_t decoder_read_frames(AudioDecoder *dec, int16_t *buffer, size_t max_frames)
{
  ma_uint64 frames_read = 0;
  ma_result res = ma_decoder_read_pcm_frames(&dec -> inner, buffer, max_frames, &frames_read);
  if (res != MA_SUCCESS && res != MA_AT_END)
  {
    return 0;
  }
  return (size_t)frames_read;
}

void decoder_close(AudioDecoder *dec)
{
  if (!dec) return;
  ma_decoder_uninit(&dec -> inner);
  free(dec);
}