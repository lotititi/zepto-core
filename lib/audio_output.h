#ifndef AUDIO_OUTPUT_H
#define AUDIO_OUTPUT_H

#include <stdint.h>

static inline int16_t audio_q16_16_to_pcm16(int32_t sample) {
  if (sample >= INT32_C(2147450880)) {
    return INT16_MAX;
  }
  const int32_t rounding = sample >= 0 ? 32768 : 32767;
  return (int16_t)((sample + rounding) >> 16);
}

#endif
