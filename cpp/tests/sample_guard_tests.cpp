#include <cassert>
#include "IrrigationSampleGuard.h"
int main(){
 irrigation::SampleGuard g(1000);
 assert(!g.pump_permitted(0));
 assert(g.record(100,true));
 assert(g.pump_permitted(1100));
 assert(!g.pump_permitted(1101));
 assert(g.faulted());
 assert(g.record(1200,true));
 assert(g.pump_permitted(1200));
 assert(!g.record(1300,false));
 assert(!g.pump_permitted(1300));
 irrigation::SampleGuard wrap(50);
 assert(wrap.record(0xfffffff0UL,true));
 assert(wrap.pump_permitted(0x00000010UL));
 assert(!wrap.pump_permitted(0x00000030UL));
 irrigation::SampleGuard invalid(0);
 assert(!invalid.record(1,true));
 assert(!invalid.pump_permitted(1));
}
