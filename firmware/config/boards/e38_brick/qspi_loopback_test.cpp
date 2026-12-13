#include "qspi_loopback.h"
#include <cassert>
#include <cstdio>
#include <random>
using namespace mpc5xx;
struct Model {
    uint16_t c=0x8004, control=0, queue=0, tx[32]{}, rx[32]{};
    uint8_t mode=4, status=0, command[32]{};
    unsigned polls=0, completeAfter=1,writes=0;
    bool corrupt=false, fault=false, wrongIndex=false, stuckEnable=false;
    uint16_t read16(unsigned a){if(a==0x18)return c;if(a==0x1a)return control;if(a>=0x140&&a<0x180)return rx[(a-0x140)/2];assert(false);return 0;}
    uint8_t read8(unsigned a){if(a==0x1e)return mode;assert(a==0x1f);if(control&0x8000){if(++polls>=completeAfter){if(fault){status=0x40;return status;}unsigned end=(queue>>8)&31;for(unsigned i=0;i<=end;++i){assert(command[i]==0x4f);rx[i]=tx[i];}if(corrupt)rx[end]^=1;status=uint8_t(0x80|(wrongIndex?(end^1):end));if(!stuckEnable)control&=0x7fff;}}return status;}
    void write8(unsigned a,uint8_t v){++writes;if(a==0x1f){assert(v==0x7f);status&=v;return;}assert(a>=0x1c0&&a<0x1e0);command[a-0x1c0]=v;}
    void write16(unsigned a,uint16_t v){++writes;if(a==0x1a){control=v;return;}if(a==0x1c){queue=v;return;}assert(a>=0x180&&a<0x1c0);tx[(a-0x180)/2]=v;}
};
int main(){std::mt19937 rng(561);uint16_t words[32];unsigned n=0;
for(unsigned len=1;len<=32;++len)for(unsigned delay=1;delay<=32;++delay){for(auto& w:words)w=uint16_t(rng());Model m;m.completeAfter=delay;assert(qspiLoopback(m,words,len,delay)==QspiResult::Ok);assert(m.polls==delay&&m.status==(len-1));++n;}
Model m;assert(qspiLoopback(m,nullptr,1,1)==QspiResult::Invalid&&!m.writes);assert(qspiLoopback(m,words,0,1)==QspiResult::Invalid);assert(qspiLoopback(m,words,33,1)==QspiResult::Invalid);assert(qspiLoopback(m,words,1,0)==QspiResult::Invalid);
m.control=0x8000;assert(qspiLoopback(m,words,1,1)==QspiResult::Busy&&!m.writes);
m=Model{};m.mode=0;assert(qspiLoopback(m,words,1,1)==QspiResult::Invalid&&!m.writes);
m=Model{};m.status=0x40;assert(qspiLoopback(m,words,1,1)==QspiResult::Fault&&!m.writes);
m=Model{};m.status=0x20;assert(qspiLoopback(m,words,1,1)==QspiResult::Fault&&!m.writes);
m=Model{};m.status=0x80;assert(qspiLoopback(m,words,1,1)==QspiResult::Ok);
m=Model{};m.completeAfter=2;assert(qspiLoopback(m,words,1,1)==QspiResult::Timeout);
m=Model{};m.corrupt=true;assert(qspiLoopback(m,words,1,1)==QspiResult::Mismatch);
m=Model{};m.fault=true;assert(qspiLoopback(m,words,1,1)==QspiResult::Fault);
m=Model{};m.wrongIndex=true;assert(qspiLoopback(m,words,1,1)==QspiResult::Fault);
m=Model{};m.stuckEnable=true;assert(qspiLoopback(m,words,1,1)==QspiResult::Fault);
printf("%u loopback combinations plus 14 negative/status cases passed\n",n);
}
