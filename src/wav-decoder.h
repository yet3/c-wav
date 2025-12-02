#ifndef WAV_DECODER_H
#define WAV_DECODER_H

#include <AudioToolbox/AudioQueue.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

enum CHUNK_TYPE {
  TYPE_JUNK,
  TYPE_FMT,
  TYPE_DATA,
  TYPE_UNKNOWN,
};

typedef struct {
  char *content_buff;
  uint16_t format_type;
  uint16_t bits_per_sample;
  uint16_t channels;
  uint32_t sample_rate;

  uint32_t audio_data_size;
  char *audio_data;
} WavDecoder;

WavDecoder WavDecoder_decode_file(char *);
void WavDecoder_free(WavDecoder *);

#endif
