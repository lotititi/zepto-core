#ifndef LIB_RETRIGGER_GRID_H
#define LIB_RETRIGGER_GRID_H

#include <stdbool.h>
#include <stdint.h>

#define RETRIGGER_GRID_TICKS_PER_16TH 48

typedef struct RetriggerGridRequest {
  uint8_t beat_count;
  uint16_t interval_ticks;
  float volume_step;
  int64_t finish_tick;
  uint8_t hold_key;
} RetriggerGridRequest;

void RetriggerGrid_init(void);
bool RetriggerGrid_request(uint8_t beat_count, uint16_t interval_ticks,
                           float volume_step, uint8_t hold_key);
bool RetriggerGrid_take(int64_t bpm_timer_counter,
                        RetriggerGridRequest *request);
int64_t RetriggerGrid_finish_tick(int64_t start_tick, uint8_t beat_count,
                                  uint16_t interval_ticks);
int64_t RetriggerGrid_next_boundary(int64_t tick);
uint16_t RetriggerGrid_pad_repeat_interval(uint16_t adc);
int64_t RetriggerGrid_next_interval_boundary(int64_t tick,
                                              uint16_t interval_ticks);
void RetriggerGrid_cancel(void);

#endif
