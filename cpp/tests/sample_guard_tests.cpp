#include "IrrigationSampleGuard.h"
#include <cassert>
#include <stdint.h>

int main() {
  irrigation::SampleGuard guard(1000);
  assert(!guard.pump_permitted(0));                 // fail-safe startup
  assert(guard.faulted());
  assert(guard.record(100, true));
  assert(guard.pump_permitted(1100));               // exact freshness boundary
  assert(!guard.pump_permitted(1101));              // stale by one millisecond
  assert(guard.faulted());
  assert(!guard.pump_permitted(1102));              // fault remains latched
  assert(guard.record(1200, true));                 // explicit valid recovery
  assert(guard.pump_permitted(1200));
  assert(!guard.record(1300, false));               // invalid sensor latches
  assert(!guard.pump_permitted(1300));
  assert(guard.record(1400, true));
  assert(guard.pump_permitted(1400));

  irrigation::SampleGuard wrap(50);
  assert(wrap.record(0xfffffff0UL, true));
  assert(wrap.pump_permitted(0x00000010UL));         // valid uint32 rollover
  assert(!wrap.pump_permitted(0x00000030UL));        // age 64, stale

  irrigation::SampleGuard invalid_zero(0);
  assert(!invalid_zero.record(1, true));
  assert(!invalid_zero.pump_permitted(1));

  irrigation::SampleGuard invalid_half_range(0x80000000UL);
  assert(!invalid_half_range.record(1, true));
  assert(!invalid_half_range.pump_permitted(1));

  irrigation::SampleGuard reset_guard(100);
  assert(reset_guard.record(10, true));
  reset_guard.reset();
  assert(reset_guard.faulted());
  assert(!reset_guard.pump_permitted(10));
  assert(reset_guard.record(11, true));
  assert(reset_guard.pump_permitted(11));
  return 0;
}
