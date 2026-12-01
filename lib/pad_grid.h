#ifndef LIB_PAD_GRID_H
#define LIB_PAD_GRID_H

#include <stdbool.h>
#include <stdint.h>

#define PAD_GRID_TICKS_PER_QUARTER 192
#define PAD_GRID_8TH_TICKS (PAD_GRID_TICKS_PER_QUARTER / 2)

typedef struct PadGridState {
  bool enabled;
  bool pending;
  uint8_t beat;
} PadGridState;

void PadGrid_init(void);
void PadGrid_request(uint8_t beat);
bool PadGrid_is_pending_for(uint8_t beat);
bool PadGrid_take(int64_t bpm_timer_counter, uint8_t *beat);

#endif
