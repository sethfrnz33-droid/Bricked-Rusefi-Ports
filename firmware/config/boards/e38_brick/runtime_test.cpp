#include "runtime.h"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace mpc5xx;
int main() {
    unsigned cases=0;
    for(size_t n=0;n<=128;++n) {
        uint8_t src[130],data[130],bss[130];
        for(size_t i=0;i<130;++i) src[i]=uint8_t(i*13u+7u);
        std::memset(data,0xa5,sizeof data); std::memset(bss,0x5a,sizeof bss);
        initializeSections(src+1,data+1,n,bss+1,n);
        for(size_t i=0;i<130;++i) {
            assert(data[i]==(i>=1&&i<=n?src[i]:0xa5));
            assert(bss[i]==(i>=1&&i<=n?0:0x5a));
        }
        initializeSections(data+1,data+1,n,nullptr,0);
        assert(std::memcmp(src+1,data+1,n)==0);
        fillStack(data+1,n,0x77); assert(untouchedStack(data+1,n,0x77)==n);
        if(n) {data[n]=0;assert(untouchedStack(data+1,n,0x77)==n-1);}
        assert(data[0]==0xa5&&data[n+1]==0xa5); ++cases;
    }
    Uptime u; assert(!u.update(0)); assert(!u.begin(0,0));
    const uint32_t rates[]={1,3,32768,1000000,4000000,56000000,UINT32_MAX};
    uint32_t seed=0x31415926u;
    for(auto rate:rates) {
        uint64_t t=UINT64_MAX-123, total=0; assert(u.begin(t,rate));
        for(unsigned j=0;j<10000;++j) {
            seed=seed*1664525u+1013904223u;
            uint32_t d=seed%1000000; total+=d;t+=d;
            assert(u.update(t));
            assert(u.micros()==total*1000000/rate);
            assert(u.fraction()==total*1000000%rate); ++cases;
        }
        auto before=u.micros();auto rem=u.fraction();
        assert(!u.update(t+uint64_t(UINT32_MAX)+1));
        assert(!u.begin(t,0)); assert(u.micros()==before&&u.fraction()==rem);
        assert(u.update(t+1)); ++total;
        assert(u.micros()==total*1000000/rate);
        assert(u.update(t+1+UINT32_MAX));total+=UINT32_MAX;
        assert(u.micros()==total*1000000/rate);
    }
    std::printf("%u cases passed (129 memory/stack, 70000 uptime); wrap, invalid rate and interval boundaries passed\n",cases);
}
