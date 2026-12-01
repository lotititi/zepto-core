#include <assert.h>
#include <stdio.h>
#include <stdint.h>

#include "../../lib/pad_grid.c"

int main(void) {
  PadGrid_init();
  uint8_t beat = 255;
  assert(!PadGrid_take(96, &beat));
  PadGrid_request(7);
  assert(PadGrid_is_pending_for(7));
  assert(!PadGrid_is_pending_for(6));
  assert(!PadGrid_take(95, &beat));
  assert(PadGrid_take(96, &beat) && beat == 7);
  assert(!PadGrid_is_pending_for(7));
  assert(!PadGrid_take(144, &beat));

  PadGrid_request(15);
  PadGrid_request(3);
  assert(!PadGrid_take(191, &beat));
  assert(PadGrid_take(192, &beat) && beat == 3);

  PadGrid_request(16);
  assert(!PadGrid_take(288, &beat));
  puts("pad grid tests passed");
  return 0;
}
