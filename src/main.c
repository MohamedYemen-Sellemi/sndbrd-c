#include <stdlib.h>
#include <stdio.h>
#include <pulse/simple.h>
#include <pulse/error.h>
#include "decoder.h"

#define FRAMES_PER_CHUNK 1024

int main(int argc, char *argv[])
{
  if (argc < 2)
  {
    fprintf(stderr, "no mp3 file given.\n");
    return 1;
  }

  AudioDecoder *dec = decoder_open(argv[1]);
  if (!dec)
  {
    fprintf(stderr, "decoder_open failed.\n");
    return 1;
  }

  pa_sample_spec ss = {
    .format = PA_SAMPLE_S16LE,
    .rate = AUDIO_SAMPLE_RATE, 
    .channels = AUDIO_CHANNELS
  };

  int pa_err = 0;
  pa_simple *stream = pa_simple_new(
    NULL,
    "soundboard",
    PA_STREAM_PLAYBACK,
    NULL,
    "playback",
    &ss,
    NULL,
    NULL,
    &pa_err
  );

  if (!stream)
  {
    fprintf(stderr, "pa_simple_new failed.\n");
    decoder_close(dec);
    return 1;
  }

  int16_t buffer[FRAMES_PER_CHUNK * AUDIO_CHANNELS];
  size_t frames_read;

  while((frames_read = decoder_read_frames(dec, buffer, FRAMES_PER_CHUNK)) > 0)
  {
    size_t bytes = frames_read * AUDIO_CHANNELS * sizeof(int16_t);
    if (pa_simple_write(stream, buffer, bytes, &pa_err) < 0)
    {
      fprintf(stderr, "pa_simple_write failed: %s\n", pa_strerror(pa_err));
      break;
    }
  }

  pa_simple_drain(stream, &pa_err);
  pa_simple_free(stream);
  decoder_close(dec);
  return 0;
}