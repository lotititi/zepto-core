#ifndef LIB_EFFECT_PAD_MAP_H
#define LIB_EFFECT_PAD_MAP_H
#include <stdint.h>
#include "definitions.h"

static int8_t effect_for_pad(uint8_t pad) {
#if defined(INCLUDE_ZEPTOCORE) && defined(ZEPTOCORE_REMOVE_FX_EXPAND) && \
    defined(ZEPTOCORE_REMOVE_FX_SCRATCH) && defined(ZEPTOCORE_REMOVE_FX_FILTER) && \
    defined(ZEPTOCORE_REMOVE_FX_REPITCH)
  if (pad < 9) return (int8_t)pad;
  switch (pad) {
    case 9: return FX_PAN;
    case 10: return FX_REVERSE;
    case 11: return FX_TAPE_STOP;
    default: return -1;
  }
#else
  return pad < 16 ? (int8_t)pad : -1;
#endif
}

static int8_t pad_for_effect(uint8_t effect) {
#if defined(INCLUDE_ZEPTOCORE) && defined(ZEPTOCORE_REMOVE_FX_EXPAND) && \
    defined(ZEPTOCORE_REMOVE_FX_SCRATCH) && defined(ZEPTOCORE_REMOVE_FX_FILTER) && \
    defined(ZEPTOCORE_REMOVE_FX_REPITCH)
  if (effect < 9) return (int8_t)effect;
  switch (effect) {
    case FX_PAN: return 9;
    case FX_REVERSE: return 10;
    case FX_TAPE_STOP: return 11;
    default: return -1;
  }
#else
  return effect < 16 ? (int8_t)effect : -1;
#endif
}
#endif
