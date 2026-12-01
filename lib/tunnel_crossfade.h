#ifndef TUNNEL_CROSSFADE_H
#define TUNNEL_CROSSFADE_H

#include <stdint.h>

#define TUNNEL_CROSSFADE_FRAMES 64

static inline uint16_t tunnel_crossfade_curve_index(uint16_t frame,
                                                    uint16_t curve_length) {
  if (curve_length <= 1 || frame >= TUNNEL_CROSSFADE_FRAMES) {
    return curve_length ? (uint16_t)(curve_length - 1) : 0;
  }
  return (uint16_t)((uint32_t)frame * (curve_length - 1) /
                    (TUNNEL_CROSSFADE_FRAMES - 1));
}

#endif
