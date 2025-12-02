#include "audio-player.h"
#include "wav-decoder.h"

int main(int argc, char *argv[]) {

  if (argc != 2) {
    fprintf(stderr, "Missing arguments: [file_path]!\n");
    return 1;
  }

  char *file_path = argv[1];

  WavDecoder decoder = WavDecoder_decode_file(file_path);

  AudioPlayer player = AudioPlayer_init(&(AudioPlayerInit){
      .bits_per_sample = decoder.bits_per_sample,
      .sample_rate = decoder.sample_rate,
      .channels = decoder.channels,

      .audio_data_size = decoder.audio_data_size,
      .audio_data = decoder.audio_data,
  });

  printf("Playing audio...\n");
  AudioPlayer_play(&player);
  printf("Finished playing audio\n");

  AudioPlayer_free(&player);
  WavDecoder_free(&decoder);

  return 0;
}
