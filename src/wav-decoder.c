#include "wav-decoder.h"

uint32_t get_chunk(char *buf, uint16_t *type, char **data_buf,
                   char *chunk_name) {
  uint32_t read_bytes = *(int *)&buf[4];

  chunk_name[4] = '\0';
  memcpy(chunk_name, buf, 4);

  if (memcmp(buf, "fmt ", 4) == 0) {
    *type = TYPE_FMT;
    *data_buf = &buf[8];
    return read_bytes;
  };

  if (memcmp(buf, "data", 4) == 0) {
    *type = TYPE_DATA;
    *data_buf = &buf[8];
    return read_bytes;
  }

  if (memcmp(buf, "JUNK", 4) == 0) {
    *type = TYPE_JUNK;
    *data_buf = &buf[8];
    return read_bytes;
  }

  if (buf[0] != 0) {
    *type = TYPE_UNKNOWN;
    *data_buf = &buf[8];
    return read_bytes;
  }

  return 0;
}

bool verify_wav_file(FILE *file, uint32_t *file_size, char **content_buff) {
  char header_buff[12];
  fread(header_buff, 1, 12, file);

  if (ferror(file)) {
    fprintf(stderr, "Error reading file\n");
    return false;
  }

  if (memcmp(header_buff, "RIFF", 4) != 0) {
    fprintf(stderr, "File missing RIFF header! \n");
    return false;
  }

  *file_size = *(int *)&header_buff[4] - 4;
  *content_buff = (char *)malloc(*file_size);

  if (memcmp(&header_buff[8], "WAVE", 4) != 0) {
    fprintf(stderr, "File type header 'WAVE' missing! \n");
    return false;
  }

  if (fread(*content_buff, 1, *file_size, file) != *file_size) {
    fprintf(stderr, "Failed to read %d bytes from file\n", *file_size);
    return false;
  };

  if (ferror(file)) {
    fprintf(stderr, "Error reading file\n");
    return false;
  }

  return true;
}

//

WavDecoder WavDecoder_decode_file(char *file_path) {
  FILE *file;
  file = fopen(file_path, "rb");

  if (file == NULL) {
    fprintf(stderr, "Couldn't open file: %s\n", file_path);
    exit(1);
  }

  uint32_t file_size = 0;
  char *content_buff = NULL;
  if (!verify_wav_file(file, &file_size, &content_buff)) {
    exit(1);
  }

  fclose(file);

  WavDecoder decoder = {
      .content_buff = content_buff,
      .format_type = 0,
      .bits_per_sample = 0,
      .channels = 0,
      .sample_rate = 0,
      .audio_data_size = 0,
      .audio_data = NULL,
  };

  int idx = 0;
  printf("\n");
  while (idx <= file_size) {
    uint16_t type = -1;
    char *data_buf;
    char chunk_name[5];
    uint32_t read_bytes =
        get_chunk(&content_buff[idx], &type, &data_buf, chunk_name);

    if (read_bytes == 0) {
      break;
    }

    idx += read_bytes + 8;
    if (type == TYPE_UNKNOWN) {
      printf("Found chunk '%s':\n", chunk_name);
      printf("Size: %d\n\n", read_bytes);
    } else if (type == TYPE_FMT) {
      decoder.format_type = *(short *)&data_buf[0];
      decoder.channels = *(short *)&data_buf[2];
      decoder.sample_rate = *(int *)&data_buf[4];
      decoder.bits_per_sample = *(short *)&data_buf[14];
      printf("Found chunk '%s':\n", chunk_name);
      printf("Size: %d, Type: %d, Channels: %d, Rate: %d, Bits: %d\n\n",
             read_bytes, decoder.format_type, decoder.channels,
             decoder.sample_rate, decoder.bits_per_sample);
    } else if (type == TYPE_DATA) {
      printf("Found chunk '%s':\n", chunk_name);
      printf("Size: %d\n\n", read_bytes);

      decoder.audio_data_size = read_bytes;
      decoder.audio_data = data_buf;
    }
  }

  printf("Finished decoding file\n");

  return decoder;
}

void WavDecoder_free(WavDecoder *decoder) {
  //
  free(decoder->content_buff);
}
