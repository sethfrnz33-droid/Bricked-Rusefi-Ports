/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "diagnostic_pipeline.h"
#include <cassert>
#include <cstdio>
struct Can {
    uint16_t words[0x180/2]{};
    unsigned writes=0;
    uint16_t read16(unsigned offset){assert(offset<0x180 && !(offset&1));return words[offset/2];}
    void write16(unsigned offset,uint16_t value){assert(offset<0x180 && !(offset&1));++writes;if(offset==0x24) words[offset/2]&=value;else words[offset/2]=value;}
    void load(unsigned slot,const mpc5xx::CanFrame& f) {
        mpc5xx::CanWords w{};assert(mpc5xx::encodeCan(f,w));auto p=0x40+8*slot;
        words[p]=0x20|f.length;words[p+1]=w.high;words[p+2]=w.low;
        for(unsigned i=0;i<4;++i)words[p+3+i]=w.payload[i];
        words[0x24/2]|=uint16_t(1u<<slot);
    }
};
struct Spi {unsigned reads=0;uint16_t read16(unsigned a){assert(a==0x305018+2*reads);return uint16_t(0x1234+reads++);}uint8_t read8(unsigned a){assert(a==0x30501b+reads);return uint8_t(0xa0+reads++);}};
int main(){
    unsigned total=0;
    for(unsigned rx=0;rx<16;++rx)for(unsigned tx=0;tx<16;++tx){if(rx==tx)continue;
        for(unsigned op=0;op<4;++op){
            Can c;Spi s;const auto p=0x40+8*tx;c.words[p]=0x80;
            c.load(rx,{0x600,4,false,false,{0x45,0x33,0x38,uint8_t(op)}});
            auto r=e38::diagnosticPipeline(c,s,rx,tx,0x600,0x601);
            if(op==1||op==2){
                assert(r==e38::PipelineResult::Submitted&&c.writes==9);
                mpc5xx::CanWords w{c.words[p+1],c.words[p+2],{c.words[p+3],c.words[p+4],c.words[p+5],c.words[p+6]}};
                mpc5xx::CanFrame f{};assert(mpc5xx::decodeCan(c.words[p],w,f)&&f.id==0x601&&f.length==8);
                if(op==1){e38::DiagnosticReport report{};for(unsigned i=0;i<8;++i)report.bytes[i]=f.data[i];uint32_t v=0;assert(e38::decodeReport(report,v)&&v==31&&s.reads==0);}
                else {const uint8_t expected[]={0x12,0x34,0x12,0x35,0x12,0x36,0xa3,0xa4};for(unsigned i=0;i<8;++i)assert(f.data[i]==expected[i]);assert(s.reads==5);}
            } else assert(r==e38::PipelineResult::Ignored&&s.reads==0&&c.writes==1);
            ++total;
        }
    }
    Can c;Spi s;assert(e38::diagnosticPipeline(c,s,0,0,0x600,0x601)==e38::PipelineResult::Invalid);
    assert(e38::diagnosticPipeline(c,s,0,1,0x600,0x601)==e38::PipelineResult::Idle);
    c.load(0,{0x600,4,false,false,{0x45,0x33,0x38,1}});
    assert(e38::diagnosticPipeline(c,s,0,1,0x600,0x601)==e38::PipelineResult::Fault);
    printf("%u integrated simulated cases plus 3 invalid/idle/busy checks passed\n",total);
}
