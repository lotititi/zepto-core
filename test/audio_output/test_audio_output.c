#include <assert.h>
#include <limits.h>
#include <stdint.h>

#include "audio_output.h"

int main(void) {
  assert(audio_q16_16_to_pcm16(0) == 0);
  assert(audio_q16_16_to_pcm16(32767) == 0);
  assert(audio_q16_16_to_pcm16(32768) == 1);
  assert(audio_q16_16_to_pcm16(-32767) == 0);
  assert(audio_q16_16_to_pcm16(-32768) == -1);
  assert(audio_q16_16_to_pcm16(98304) == 2);
  assert(audio_q16_16_to_pcm16(-98304) == -2);
  assert(audio_q16_16_to_pcm16(INT32_MAX) == INT16_MAX);
  assert(audio_q16_16_to_pcm16(INT32_MIN) == INT16_MIN);
  assert(audio_q16_16_to_pcm16(INT32_C(2147450879)) == INT16_MAX);
  assert(audio_q16_16_to_pcm16(INT32_C(2147450880)) == INT16_MAX);
  return 0;
}
