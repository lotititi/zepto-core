#include "pad_grid.h"
#include <stddef.h>

static PadGridState pad_grid;

void PadGrid_init(void) {
  pad_grid.enabled = true;
  pad_grid.pending = false;
  pad_grid.beat = 0;
}

void PadGrid_request(uint8_t beat) {
  if (!pad_grid.enabled || beat >= 16) {
    return;
  }
  pad_grid.pending = true;
  pad_grid.beat = beat;
}

bool PadGrid_is_pending_for(uint8_t beat) {
  return pad_grid.pending && pad_grid.beat == beat;
}

bool PadGrid_take(int64_t bpm_timer_counter, uint8_t *beat) {
  if (!pad_grid.pending || bpm_timer_counter < 0 ||
      bpm_timer_counter % PAD_GRID_8TH_TICKS != 0) {
    return false;
  }
  pad_grid.pending = false;
  if (beat != NULL) {
    *beat = pad_grid.beat;
  }
  return true;
}
