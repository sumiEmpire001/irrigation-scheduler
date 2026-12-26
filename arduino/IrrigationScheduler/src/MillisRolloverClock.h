#ifndef LORD_SUMI_MILLIS_ROLLOVER_CLOCK_H
#define LORD_SUMI_MILLIS_ROLLOVER_CLOCK_H
#include <stdint.h>
namespace irrigation {
// Converts wrapping Arduino millis() samples to monotonic elapsed seconds.
// tick() must be called at least once per 2^31 milliseconds.
class MillisRolloverClock {
 public:
  MillisRolloverClock() : previous_ms_(0U), elapsed_ms_(0U), started_(false) {}
  double tick(uint32_t now_ms) {
    if (!started_) { previous_ms_ = now_ms; started_ = true; return 0.0; }
    const uint32_t delta = static_cast<uint32_t>(now_ms - previous_ms_);
    previous_ms_ = now_ms;
    elapsed_ms_ += static_cast<uint64_t>(delta);
    return static_cast<double>(elapsed_ms_) / 1000.0;
  }
  void reset() { previous_ms_ = 0U; elapsed_ms_ = 0U; started_ = false; }
  uint64_t elapsed_milliseconds() const { return elapsed_ms_; }
 private:
  uint32_t previous_ms_;
  uint64_t elapsed_ms_;
  bool started_;
};
}
#endif
