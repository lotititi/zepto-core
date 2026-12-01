#include <assert.h>
#include <stdint.h>

#include "tunnel_crossfade.h"

int main(void) {
  assert(tunnel_crossfade_curve_index(0, 256) == 0);
  assert(tunnel_crossfade_curve_index(TUNNEL_CROSSFADE_FRAMES - 1, 256) == 255);
  assert(tunnel_crossfade_curve_index(0, 441) == 0);
  assert(tunnel_crossfade_curve_index(TUNNEL_CROSSFADE_FRAMES - 1, 441) == 440);
  assert(tunnel_crossfade_curve_index(TUNNEL_CROSSFADE_FRAMES, 441) == 440);
  assert(tunnel_crossfade_curve_index(0, 1) == 0);
  assert(tunnel_crossfade_curve_index(0, 0) == 0);

  for (uint16_t curve_length = 2; curve_length <= 441; ++curve_length) {
    uint16_t previous = 0;
    for (uint16_t frame = 0; frame < TUNNEL_CROSSFADE_FRAMES; ++frame) {
      uint16_t index = tunnel_crossfade_curve_index(frame, curve_length);
      assert(index < curve_length);
      assert(frame == 0 || index >= previous);
      previous = index;
    }
    assert(previous == curve_length - 1);
  }
  return 0;
}
