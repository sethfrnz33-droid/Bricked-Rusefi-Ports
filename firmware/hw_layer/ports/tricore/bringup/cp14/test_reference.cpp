#include "cp14_reference.hpp"
#include <cassert>
#include <iostream>
#include <limits>
using namespace cp14;
int main() {
    unsigned checks=0;
    auto check=[&](bool pass){++checks;assert(pass);};
    ReferenceSamples samples;
    for(unsigned m=0;m<2;++m) for(unsigned i=0;i<(m?16:32);++i) {
        const auto r=route(m,i); check(r.has_value());
        check(r->module==m && r->input==i);
        check(!samples.read(m,i,0,0));
        for(unsigned bits: {8u,10u,12u}) {
            const bool populated=r->net!="NC";
            check(samples.ingest(m,i,{static_cast<uint16_t>((1u<<bits)-1),static_cast<uint8_t>(bits),100})==populated);
            const auto s=samples.read(m,i,100,0); check(s.has_value()==populated);
            if(s) check(s->raw==(1u<<bits)-1 && s->resolution==bits);
            check(!samples.ingest(m,i,{static_cast<uint16_t>(1u<<bits),static_cast<uint8_t>(bits),101}));
        }
        check(!samples.read(m,i,99,100)); check(!samples.read(m,i,102,1));
        check(!samples.ingest(m,i,{1,9,102}));
        check(!samples.ingest(m,i,{1,12,99}));
    }
    for(unsigned i=0;i<4;++i) {
        check(sharedInput(1,i)->input==i+4 && sharedInput(0,i+4)->input==i);
        check(sharedInput(1,i)->net==route(1,i)->net);
    }
    check(!sharedInput(0,3)); check(!sharedInput(1,4));
    check(!route(0,32)); check(!route(1,16)); check(!route(2,0));
    check(!samples.ingest(256,0,{1,12,0})); check(!samples.read(0,256,0,0));
    samples.clear();
    check(samples.ingest(0,4,{100,12,5})); check(!samples.read(1,0,5,0));
    check(samples.ingest(1,0,{200,12,6})); check(samples.read(0,4,6,1)->raw==100);
    check(samples.read(1,0,6,0)->raw==200);
    samples.clear(); check(!samples.read(1,0,6,0));
    check(samples.ingest(0,4,{0,8,std::numeric_limits<uint64_t>::max()}));
    check(samples.read(0,4,std::numeric_limits<uint64_t>::max(),0)->raw==0);
    std::cout<<checks<<" checks passed\n";
}
