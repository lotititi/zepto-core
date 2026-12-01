#include <assert.h>
#include "effect_pad_map.h"

int main(void) {
#if defined(INCLUDE_ZEPTOCORE)
  for (uint8_t pad = 0; pad < 9; pad++) {
    assert(effect_for_pad(pad) == pad);
    assert(pad_for_effect(pad) == pad);
  }
  assert(effect_for_pad(9) == FX_PAN);
  assert(effect_for_pad(10) == FX_REVERSE);
  assert(effect_for_pad(11) == FX_TAPE_STOP);
  assert(effect_for_pad(12) == -1);
  assert(effect_for_pad(13) == -1);
  assert(effect_for_pad(14) == -1);
  assert(effect_for_pad(15) == -1);
  assert(pad_for_effect(FX_EXPAND) == -1);
  assert(pad_for_effect(FX_PAN) == 9);
  assert(pad_for_effect(FX_SCRATCH) == -1);
  assert(pad_for_effect(FX_FILTER) == -1);
  assert(pad_for_effect(FX_REPITCH) == -1);
  assert(pad_for_effect(FX_REVERSE) == 10);
  assert(pad_for_effect(FX_TAPE_STOP) == 11);
#else
  for (uint8_t pad = 0; pad < 16; pad++) {
    assert(effect_for_pad(pad) == pad);
    assert(pad_for_effect(pad) == pad);
  }
#endif
  assert(effect_for_pad(16) == -1);
  assert(pad_for_effect(16) == -1);
  return 0;
}
