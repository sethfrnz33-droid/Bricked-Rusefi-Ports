#include "decrementer.h"
#include "scheduler.h"
#include <cassert>
#include <cstdio>
int main() {
    using namespace mpc5xx;
    TickScheduler s; TimerPlan p{}; DueEvents e{};
    uint64_t tick=UINT64_MAX-17, elapsed=0, a=0, b=0;
    s.begin(tick);
    assert(s.arm(0,3,3)&&s.arm(1,17,17));
    assert(s.arm(2,UINT32_MAX));
    for(unsigned i=0;i<10000;++i) {
        assert(planDecrementer(s.nextDelay(),7,p));
        assert(p.ticks>=1&&p.ticks<=7&&p.reload+1==p.ticks);
        uint32_t delay=p.ticks+(i%11==0?19:0);
        tick+=delay; elapsed+=delay;
        assert(s.poll(tick,e)); a+=e.count[0]; b+=e.count[1];
        assert(a==elapsed/3&&b==elapsed/17&&e.count[2]==0);
        assert(s.nextDelay()==(3-elapsed%3 < 17-elapsed%17 ? 3-elapsed%3 : 17-elapsed%17));
    }
    s.begin(tick); assert(s.arm(2,UINT32_MAX));
    assert(planDecrementer(s.nextDelay(),0x80000000u,p)&&p.ticks==0x80000000u);
    tick+=p.ticks; assert(s.poll(tick,e)&&e.mask==0);
    assert(planDecrementer(s.nextDelay(),0x80000000u,p)&&p.ticks==0x7fffffffu);
    tick+=p.ticks; assert(s.poll(tick,e)&&e.mask==4&&e.count[2]==1);
    assert(planDecrementer(s.nextDelay(),0x80000000u,p)&&p.ticks==0x80000000u);
    puts("10000 combined scheduler/timer rounds plus long and idle deadlines passed");
}
