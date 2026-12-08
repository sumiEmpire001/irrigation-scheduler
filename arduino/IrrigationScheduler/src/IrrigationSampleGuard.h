#ifndef LORD_SUMI_IRRIGATION_SAMPLE_GUARD_H
#define LORD_SUMI_IRRIGATION_SAMPLE_GUARD_H
#include <stdint.h>
namespace irrigation {
class SampleGuard {
 public:
  explicit SampleGuard(uint32_t max_age_ms):max_age_(max_age_ms),last_(0),seen_(false),fault_(true){}
  bool record(uint32_t now,bool sensor_valid) {
    if(max_age_==0 || max_age_>0x7fffffffUL || !sensor_valid) {
      fault_=true; return false;
    }
    last_=now; seen_=true; fault_=false; return true;
  }
  bool pump_permitted(uint32_t now) {
    if(max_age_==0 || max_age_>0x7fffffffUL || !seen_ || fault_ ||
       (uint32_t)(now-last_)>max_age_) {
      fault_=true; return false;
    }
    return true;
  }
  bool faulted() const { return fault_; }
  void reset() { seen_=false; fault_=true; last_=0; }
 private:
  uint32_t max_age_,last_; bool seen_,fault_;
};
}
#endif
