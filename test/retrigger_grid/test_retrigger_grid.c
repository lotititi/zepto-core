#include <assert.h>
#include <stdio.h>

#include "../../lib/retrigger_grid.c"

int main(void) {
  RetriggerGrid_init();
  RetriggerGridRequest request = {0};

  assert(RetriggerGrid_request(12, 24, 0.125f, 4));
  assert(!RetriggerGrid_take(47, &request));
  assert(RetriggerGrid_take(48, &request));
  assert(request.beat_count == 12);
  assert(request.interval_ticks == 24);
  assert(request.volume_step == 0.125f);
  assert(request.finish_tick == 336);
  assert(request.hold_key == 4);
  assert(!RetriggerGrid_take(96, &request));

  assert(RetriggerGrid_request(8, 54, 0.25f, 8));
  assert(RetriggerGrid_request(6, 32, 0.5f, 6));
  assert(!RetriggerGrid_take(-48, &request));
  assert(!RetriggerGrid_take(143, &request));
  assert(RetriggerGrid_take(144, &request));
  assert(request.beat_count == 6);
  assert(request.interval_ticks == 32);
  assert(request.volume_step == 0.5f);
  assert(request.finish_tick == 336);
  assert(request.hold_key == 6);

  assert(!RetriggerGrid_request(0, 48, 0.0f, 4));
  assert(!RetriggerGrid_request(4, 0, 0.25f, 4));
  assert(RetriggerGrid_next_boundary(48) == 48);
  assert(RetriggerGrid_next_boundary(49) == 96);
  assert(RetriggerGrid_next_boundary(96) == 96);
  assert(RetriggerGrid_pad_repeat_interval(0) == 96);
  assert(RetriggerGrid_pad_repeat_interval(1023) == 96);
  assert(RetriggerGrid_pad_repeat_interval(1024) == 48);
  assert(RetriggerGrid_pad_repeat_interval(2047) == 48);
  assert(RetriggerGrid_pad_repeat_interval(2048) == 24);
  assert(RetriggerGrid_pad_repeat_interval(3071) == 24);
  assert(RetriggerGrid_pad_repeat_interval(3072) == 12);
  assert(RetriggerGrid_pad_repeat_interval(4095) == 12);
  assert(RetriggerGrid_next_interval_boundary(96, 96) == 192);
  assert(RetriggerGrid_next_interval_boundary(97, 96) == 192);
  assert(RetriggerGrid_next_interval_boundary(97, 48) == 144);
  assert(RetriggerGrid_next_interval_boundary(97, 24) == 120);
  assert(RetriggerGrid_next_interval_boundary(97, 12) == 108);
  assert(RetriggerGrid_next_interval_boundary(-1, 24) == 0);
  assert(RetriggerGrid_next_interval_boundary(20, 0) == 0);
  assert(!RetriggerGrid_take(192, &request));
  assert(RetriggerGrid_finish_tick(48, 2, 36) == 144);
  assert(RetriggerGrid_finish_tick(48, 8, 8) == 144);
  assert(RetriggerGrid_finish_tick(48, 1, 24) == 96);

  assert(RetriggerGrid_request(4, 16, 0.25f, 4));
  RetriggerGrid_cancel();
  assert(!RetriggerGrid_take(240, &request));
  assert(RetriggerGrid_request(4, 16, 0.25f, 4));
  assert(!RetriggerGrid_take(240, 0));
  assert(RetriggerGrid_take(240, &request));

  puts("retrigger grid tests passed");
  return 0;
}
