#include "toucan_frame.h"
#include <cassert>
#include <cstdio>
#include <random>
using namespace mpc5xx;
int main(){
    CanWords w{}; CanFrame f{0x123,4,false,false,{0x12,0x34,0xab,0xcd}};
    assert(encodeCan(f,w)&&w.high==0x2460&&w.low==0&&w.payload[0]==0x1234&&w.payload[1]==0xabcd);
    f={0x18daf110,2,true,false,{0x11,0x22}};
    assert(encodeCan(f,w)&&w.high==0xc6dd&&w.low==0xe220&&w.payload[0]==0x1122);
    std::mt19937 g(561); unsigned n=0;
    auto check=[&](uint32_t id,bool ext,bool remote,uint8_t len){
        CanFrame a{id,len,ext,remote,{}}; for(auto& d:a.data)d=uint8_t(g());
        assert(encodeCan(a,w));
        if(!ext)w.low=uint16_t(g());
        CanFrame b{}; assert(decodeCan(uint16_t(0xa520|len),w,b));
        assert(b.id==id&&b.extended==ext&&b.remote==remote&&b.length==len);
        for(unsigned i=0;i<8;++i)assert(b.data[i]==(!remote&&i<len?a.data[i]:0));
        ++n;
    };
    for(unsigned id=0;id<2048;++id)for(unsigned len=0;len<=8;++len)for(bool remote:{false,true})check(id,false,remote,uint8_t(len));
    for(unsigned i=0;i<100000;++i)check(g()&0x1fffffffu,true,i%2,uint8_t(i%9));
    f={0x800,8,false,false,{}}; assert(!encodeCan(f,w));
    f={0x20000000,8,true,false,{}}; assert(!encodeCan(f,w));
    f={0,9,true,false,{}}; assert(!encodeCan(f,w));
    for(unsigned i=9;i<16;++i)assert(!decodeCan(uint16_t(i),w,f));
    printf("%u CAN frame round trips passed\n",n);
}
