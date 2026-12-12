#include "adc_frame.hpp"
#include <cassert>
#include <iostream>
#include <algorithm>
#include <random>
using namespace bricked::tricore;
int main(){
    unsigned checks=0; auto check=[&](bool x){++checks;assert(x);};
    AdcAcquisition a;
    std::array<unsigned,48> order{}; for(unsigned i=0;i<48;++i) order[i]=i;
    std::mt19937 rng(1796);
    for(unsigned run=0;run<100;++run){
        std::shuffle(order.begin(),order.end(),rng);
        check(a.begin({0xffffffffu,0xffffu},100,200));
        for(auto i:order) check(a.accept(i/32,i%32,{static_cast<uint16_t>(i),12,100+i},true));
        auto f=a.finish(150,50); check(bool(f)); check(f->endUs==147);
        for(unsigned i=0;i<48;++i){auto s=f->read(i/32,i%32);check(s && s->raw==i && s->timeUs==100+i);}
        check(!a.finish(150,50)); check(!f->read(2,0)); check(!f->read(1,16));
    }
    check(!a.begin({0,0},0,1)); check(!a.begin({0,0x10000},0,1)); check(!a.begin({1,0},2,1));
    for(unsigned fault=0;fault<12;++fault){
        check(a.begin({3,0},10,20)); check(a.accept(0,0,{1,8,10},true));
        switch(fault){
        case 0: check(!a.accept(0,0,{1,8,10},true));break;
        case 1: check(!a.accept(0,2,{1,8,10},true));break;
        case 2: check(!a.accept(2,0,{1,8,10},true));break;
        case 3: check(!a.accept(1,16,{1,8,10},true));break;
        case 4: check(!a.accept(0,1,{256,8,10},true));break;
        case 5: check(!a.accept(0,1,{1,9,10},true));break;
        case 6: check(!a.accept(0,1,{1,8,9},true));break;
        case 7: check(!a.accept(0,1,{1,8,21},true));break;
        case 8: check(!a.accept(0,1,{1,8,10},false));break;
        case 9: a.abort();break;
        case 10: break;
        case 11: check(a.accept(0,1,{1,8,19},true)); check(!a.finish(18,20));break;
        }
        check(!a.finish(20,20));
    }
    check(a.begin({1,0},10,30));check(a.accept(0,0,{255,8,10},true));check(!a.finish(25,14));
    check(a.begin({1,0},10,30));check(a.accept(0,0,{1023,10,10},true));check(!a.finish(31,30));
    check(a.begin({1,0},UINT64_MAX,UINT64_MAX));check(a.accept(0,0,{4095,12,UINT64_MAX},true));
    auto f=a.finish(UINT64_MAX,0);check(bool(f));check(!f->read(0,1));check(!f->read(1,0));
    std::cout<<checks<<" checks passed\n";
}
