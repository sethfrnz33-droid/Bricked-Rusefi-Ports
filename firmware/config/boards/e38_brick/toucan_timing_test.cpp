#include "toucan_timing.h"
#include <cassert>
#include <cstdio>
#include <random>
using namespace mpc5xx;
int main(){
    unsigned cases=0;
    auto check=[&](uint32_t hz,uint32_t rate,uint16_t sample,uint8_t prop,uint8_t sjw){
        CanTiming t{999,99,99,99,99,99,99,99};
        bool ok=planCanTiming(hz,rate,sample,prop,sjw,t);
        unsigned bestT=0,bestE=0,bestP=0,bestD=0,bestProp=0,bestP2=0;
        if(hz&&rate&&rate<=1000000&&sample>0&&sample<1000&&prop>=1&&prop<=8&&sjw>=1&&sjw<=4){
            for(unsigned a=prop;a<=8;++a)for(unsigned b=sjw;b<=8;++b)for(unsigned c=2;c<=8;++c){
                unsigned tq=1+a+b+c;
                if(tq<8||c<sjw||a+b<c)continue;
                uint64_t denom=uint64_t(rate)*tq;
                if(hz%denom)continue;
                unsigned d=unsigned(hz/denom);
                if(!d||d>256||d*tq<10||(d==1&&c<3))continue;
                int e=int(1000*(1+a+b))-int(sample*tq);unsigned err=unsigned(e<0?-e:e);
                if(!bestT||err*bestT<bestE*tq||(err*bestT==bestE*tq&&(tq>bestT||(tq==bestT&&b>bestP)))){
                    bestT=tq;bestE=err;bestP=b;bestD=d;bestProp=a;bestP2=c;
                }
            }
        }
        assert(ok==(bestT!=0));
        if(ok){assert(t.divisor==bestD&&t.prop==bestProp&&t.phase1==bestP&&t.phase2==bestP2&&t.sjw==sjw);
            assert(t.ctrl1Timing==t.prop-1&&t.presdiv==t.divisor-1&&t.ctrl2==((sjw-1)<<6| (t.phase1-1)<<3 | (t.phase2-1)));}
        else assert(t.divisor==999&&t.prop==99&&t.phase1==99&&t.phase2==99&&t.sjw==99&&t.ctrl1Timing==99&&t.presdiv==99&&t.ctrl2==99);
        ++cases;
    };
    for(uint32_t hz:{8000000u,16000000u,20000000u,25000000u,40000000u,56000000u})for(uint32_t rate:{125000u,250000u,500000u,1000000u})for(uint16_t sample:{750,800,875})for(uint8_t prop:{1,4,8})for(uint8_t sjw:{1,2,4})check(hz,rate,sample,prop,sjw);
    std::mt19937 g(561);
    for(unsigned i=0;i<10000;++i){uint32_t rate=1+g()%1000000, clocks=1+g()%6500;uint64_t h=uint64_t(rate)*clocks;check(h>UINT32_MAX?0:uint32_t(h),rate,uint16_t(1+g()%999),uint8_t(1+g()%8),uint8_t(1+g()%4));}
    for(uint32_t hz:{0u,1u,499999u,500001u,UINT32_MAX})check(hz,500000,875,1,1);
    check(40000000,0,875,1,1);check(40000000,1000001,875,1,1);check(40000000,500000,0,1,1);check(40000000,500000,1000,1,1);check(40000000,500000,875,0,1);check(40000000,500000,875,9,1);check(40000000,500000,875,1,0);check(40000000,500000,875,1,5);
    CanTiming t{};assert(planCanTiming(40000000,500000,875,1,1,t));
    printf("%u timing cases passed; 40 MHz example: divisor %u, segments %u/%u/%u, registers %02x/%02x/%02x\n",cases,t.divisor,t.prop,t.phase1,t.phase2,t.ctrl1Timing,t.presdiv,t.ctrl2);
}
