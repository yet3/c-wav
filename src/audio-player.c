#include "audio-player.h"

static bool is_playing = true;

static void AudioQueue_callback(void *inUserData, AudioQueueRef inAQ,
                                AudioQueueBufferRef inBuffer) {
  is_playing = false;
}

AudioPlayer AudioPlayer_init(AudioPlayerInit *data) {

  uint32_t bytes_per_frame = (data->bits_per_sample / 8) * data->channels;
  uint32_t frames_per_packet = 1;
  AudioStreamBasicDescription audio_format = {
      .mSampleRate = (double)data->sample_rate,
      .mFormatID = kAudioFormatLinearPCM,
      .mFormatFlags = kAudioFormatFlagIsPacked,
      .mBitsPerChannel = data->bits_per_sample,
      .mChannelsPerFrame = data->channels,
      .mBytesPerFrame = bytes_per_frame,
      .mFramesPerPacket = frames_per_packet,
      .mBytesPerPacket = bytes_per_frame * frames_per_packet,
  };

  if (data->bits_per_sample > 8) {
    audio_format.mFormatFlags |= kAudioFormatFlagIsSignedInteger;
  }

  AudioPlayer player = {
      .audio_format = audio_format,
  };

  OSStatus queue_status = AudioQueueNewOutput(
      &audio_format, AudioQueue_callback, NULL, CFRunLoopGetCurrent(),
      kCFRunLoopDefaultMode, 0, &player.queue);

  if (queue_status != noErr || player.queue == NULL) {
    fprintf(stderr, "Failed to create AudioQueue: %d\n", queue_status);
    exit(1);
  }

  OSStatus buffer_status = AudioQueueAllocateBuffer(
      player.queue, data->audio_data_size, &player.audio_buffer);

  if (buffer_status != noErr || player.audio_buffer == NULL) {
    fprintf(stderr, "Failed to allocate AudioQueue buffer: %d\n",
            buffer_status);
    exit(1);
  }
  memcpy(player.audio_buffer->mAudioData, data->audio_data,
         data->audio_data_size);
  player.audio_buffer->mAudioDataByteSize = data->audio_data_size;

  return player;
}

void AudioPlayer_play(AudioPlayer *player) {

  OSStatus enqueu_status =
      AudioQueueEnqueueBuffer(player->queue, player->audio_buffer, 0, NULL);
  if (enqueu_status != noErr) {
    fprintf(stderr, "Failed to enqueue buffer: %d\n", enqueu_status);
    exit(1);
  }

  OSStatus start_status = AudioQueueStart(player->queue, NULL);
  if (start_status != noErr) {
    fprintf(stderr, "Filaed to start queue: %d\n", start_status);
    exit(1);
  }

  while (is_playing) {
    CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.01, true);
  }

  usleep(1000 * 100);
}

void AudioPlayer_free(AudioPlayer *player) {
  AudioQueueStop(player->queue, true);
  AudioQueueFreeBuffer(player->queue, player->audio_buffer);
  AudioQueueDispose(player->queue, true);
}
