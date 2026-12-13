#include "decrementer.h"
#include <cassert>
#include <cstdio>
#include <random>
int main() {
    using namespace mpc5xx;
    TimerPlan p{42,43};
    assert(!planDecrementer(1,0,p)&&p.ticks==42&&p.reload==43);
    assert(!planDecrementer(1,0x80000001u,p)&&p.ticks==42&&p.reload==43);
    const uint32_t v[]={0,1,2,100,0x7fffffffu,0x80000000u,0xffffffffu};
    unsigned n=0;
    auto check=[&](uint32_t next,uint32_t m){
        TimerPlan t{42,43}; bool ok=planDecrementer(next,m,t);
        assert(ok==(m>=1&&m<=0x80000000u));
        if(ok){uint64_t expected=next? (next<m?next:m):m;
            assert(t.ticks==expected&&uint64_t(t.reload)+1==expected&&t.reload<=0x7fffffffu);
            assert(uint32_t(t.reload-(t.ticks-1))==0);
            assert(uint32_t(t.reload-t.ticks)==UINT32_MAX);
        }else assert(t.ticks==42&&t.reload==43);
        ++n;
    };
    for(auto a:v)for(auto b:v)check(a,b);
    std::mt19937 gen(561);
    for(unsigned i=0;i<100000;++i){uint32_t a=gen(),b=gen();check(a,b);}
    printf("%u timer planning checks passed\n",n);
}
