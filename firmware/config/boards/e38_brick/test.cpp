#include "timebase.h"
#include <cassert>
#include <cstdio>
int main() {
    unsigned i=0, j=0;
    const uint32_t hi[]={7,8,8,8}, lo[]={0xffffffffu,3};
    auto s=mpc5xx::coherentSample([&]{return hi[i++];},[&]{return lo[j++];});
    assert(s.upper==8 && s.lower==3 && i==4 && j==2);
    assert(mpc5xx::elapsedTicks({0xffffffffu,0xfffffffeu},{0,2})==4);
    uint64_t v=123;
    assert(!mpc5xx::intervalMicros(1,0,v) && v==123);
    const uint32_t values[]={0,1,2,1000,1000000,0x80000000u,0xffffffffu};
    const uint32_t rates[]={1,1000,1000000,4000000,56000000,0xffffffffu};
    unsigned cases=0;
    for(auto d:values) for(auto r:rates) {
        assert(mpc5xx::intervalMicros(d,r,v) && v==uint64_t(d)*1000000/r); ++cases;
    }
    uint32_t seed=0x12345678u;
    for(unsigned k=0;k<100000;k++) {
        seed=seed*1664525u+1013904223u; uint32_t d=seed;
        seed=seed*1664525u+1013904223u; uint32_t r=seed|1u;
        assert(mpc5xx::intervalMicros(d,r,v) && v==uint64_t(d)*1000000/r); ++cases;
    }
    std::printf("%u conversion cases; rollover and invalid rate passed\n",cases);
}
