#ifndef AUDIO_PLAYER_H
#define AUDIO_PLAYER_H

#include <AudioToolbox/AudioToolbox.h>
#include <CoreFoundation/CFRunLoop.h>

typedef struct {
  uint16_t bits_per_sample;
  uint16_t channels;
  uint32_t sample_rate;

  uint32_t audio_data_size;
  char *audio_data;
} AudioPlayerInit;

typedef struct {
  AudioStreamBasicDescription audio_format;
  AudioQueueRef queue;
  AudioQueueBufferRef audio_buffer;
} AudioPlayer;

AudioPlayer AudioPlayer_init(AudioPlayerInit *);
void AudioPlayer_play(AudioPlayer *);
void AudioPlayer_free(AudioPlayer *);

#endif
