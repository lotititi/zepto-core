#include "retrigger_grid.h"

static bool retrigger_grid_pending;
static RetriggerGridRequest pending_request;

void RetriggerGrid_init(void) { RetriggerGrid_cancel(); }

bool RetriggerGrid_request(uint8_t beat_count, uint16_t interval_ticks,
                           float volume_step, uint8_t hold_key) {
  if (beat_count == 0 || interval_ticks == 0) {
    return false;
  }
  pending_request.beat_count = beat_count;
  pending_request.interval_ticks = interval_ticks;
  pending_request.volume_step = volume_step;
  pending_request.hold_key = hold_key;
  retrigger_grid_pending = true;
  return true;
}

bool RetriggerGrid_take(int64_t bpm_timer_counter,
                        RetriggerGridRequest *request) {
  if (!retrigger_grid_pending || request == 0 || bpm_timer_counter < 0 ||
      bpm_timer_counter % RETRIGGER_GRID_TICKS_PER_16TH != 0) {
    return false;
  }
  *request = pending_request;
  request->finish_tick =
      RetriggerGrid_finish_tick(bpm_timer_counter, request->beat_count,
                                request->interval_ticks);
  retrigger_grid_pending = false;
  return true;
}

int64_t RetriggerGrid_finish_tick(int64_t start_tick, uint8_t beat_count,
                                  uint16_t interval_ticks) {
  if (beat_count == 0 || interval_ticks == 0) {
    return start_tick;
  }
  const uint32_t duration_ticks = (uint32_t)beat_count * interval_ticks;
  const uint32_t last_pulse_ticks = (uint32_t)(beat_count - 1) * interval_ticks;
  uint32_t finish_offset =
      ((duration_ticks + RETRIGGER_GRID_TICKS_PER_16TH / 2) /
       RETRIGGER_GRID_TICKS_PER_16TH) *
      RETRIGGER_GRID_TICKS_PER_16TH;
  if (finish_offset < last_pulse_ticks) {
    finish_offset =
        ((last_pulse_ticks + RETRIGGER_GRID_TICKS_PER_16TH - 1) /
         RETRIGGER_GRID_TICKS_PER_16TH) *
        RETRIGGER_GRID_TICKS_PER_16TH;
  }
  return start_tick + finish_offset;
}

int64_t RetriggerGrid_next_boundary(int64_t tick) {
  if (tick <= 0) {
    return 0;
  }
  const int64_t remainder = tick % RETRIGGER_GRID_TICKS_PER_16TH;
  return remainder == 0 ? tick
                        : tick + RETRIGGER_GRID_TICKS_PER_16TH - remainder;
}

uint16_t RetriggerGrid_pad_repeat_interval(uint16_t adc) {
  if (adc >= 3072) {
    return RETRIGGER_GRID_TICKS_PER_16TH / 4;
  }
  if (adc >= 2048) {
    return RETRIGGER_GRID_TICKS_PER_16TH / 2;
  }
  if (adc >= 1024) {
    return RETRIGGER_GRID_TICKS_PER_16TH;
  }
  return RETRIGGER_GRID_TICKS_PER_16TH * 2;
}

int64_t RetriggerGrid_next_interval_boundary(int64_t tick,
                                              uint16_t interval_ticks) {
  if (tick < 0 || interval_ticks == 0) {
    return 0;
  }
  const int64_t remainder = tick % interval_ticks;
  return remainder == 0 ? tick + interval_ticks
                        : tick + interval_ticks - remainder;
}

void RetriggerGrid_cancel(void) { retrigger_grid_pending = false; }
