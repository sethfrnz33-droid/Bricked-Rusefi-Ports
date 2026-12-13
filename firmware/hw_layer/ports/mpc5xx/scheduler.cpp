/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "scheduler.h"
namespace mpc5xx {
void TickScheduler::begin(uint64_t now) {
    for (auto& s : slots_) { s.remaining=0; s.period=0; }
    last_=now; started_=true;
}
bool TickScheduler::arm(unsigned i, uint32_t delay, uint32_t period) {
    if (!started_ || i>=8 || !delay) return false;
    slots_[i]={delay,period}; return true;
}
bool TickScheduler::cancel(unsigned i) {
    if (!started_ || i>=8) return false;
    slots_[i]={0,0}; return true;
}
bool TickScheduler::poll(uint64_t now, DueEvents& events) {
    uint64_t elapsed=now-last_;
    if (!started_ || elapsed>UINT32_MAX) return false;
    uint32_t dt=uint32_t(elapsed);
    events.mask=0;
    for (unsigned i=0;i<8;++i) {
        auto& s=slots_[i]; events.count[i]=0;
        if (!s.remaining) continue;
        if (dt<s.remaining) { s.remaining-=dt; continue; }
        events.mask|=1u<<i;
        uint32_t late=dt-s.remaining;
        if (s.period) {
            events.count[i]=1+late/s.period;
            s.remaining=s.period-late%s.period;
        } else { events.count[i]=1; s.remaining=0; }
    }
    last_=now; return true;
}
uint32_t TickScheduler::nextDelay() const {
    if (!started_) return 0;
    uint32_t best=0;
    for (const auto& s:slots_) if (s.remaining && (!best || s.remaining<best)) best=s.remaining;
    return best;
}
}
