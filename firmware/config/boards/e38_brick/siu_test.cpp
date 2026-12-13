#include "siu_interrupt.h"
#include <cassert>
#include <cstdio>
#include <random>
using namespace mpc5xx;
int main(){
 unsigned cases=0; std::mt19937 g(561);
 for(bool enhanced:{false,true}){
  unsigned n=enhanced?48:16;
  for(unsigned i=0;i<n;++i){
   SiuSnapshot s{0,~0u,0,~0u,i*4u<<24,enhanced};
   if(i<32)s.pending0=0x80000000u>>i;else s.pending1=0x80000000u>>(i-32);
   auto r=selectSiu(s); assert(r.status==IrqStatus::Ready&&r.index==i);
   auto x=describeSiu(enhanced,i); assert(x.kind!=IrqSource::Invalid);
   if(enhanced){assert(x.kind==(i%6==0?IrqSource::External:i%6==1?IrqSource::Level:IrqSource::Imb));assert(x.number==(i%6<2?i/6:i/6*4+i%6-2));}
   else assert(x.number==i/2&&x.kind==(i%2?IrqSource::Level:IrqSource::External));
   s.sivec^=0x01000000u;assert(selectSiu(s).status==IrqStatus::Inconsistent);++cases;
  }
  for(unsigned i=n;i<256;++i)assert(describeSiu(enhanced,i).kind==IrqSource::Invalid);
  for(unsigned j=0;j<50000;++j){
   SiuSnapshot s{uint32_t(g()),uint32_t(g()),uint32_t(g()),uint32_t(g()),0,enhanced};
   if(j%10==0)s.mask0=s.mask1=0;
   unsigned first=n;
   for(unsigned i=0;i<n;++i){bool bit=i<32?((s.pending0&s.mask0)&(0x80000000u>>i)):((s.pending1&s.mask1)&(0x80000000u>>(i-32)));if(bit){first=i;break;}}
   s.sivec=(first==n?0xffu:first*4u)<<24;
   auto r=selectSiu(s);
   if(first==n)assert(r.status==IrqStatus::None&&r.index==255);
   else {assert(r.status==IrqStatus::Ready&&r.index==first);s.sivec^=0x04000000u;assert(selectSiu(s).status==IrqStatus::Inconsistent);}
   ++cases;
  }
 }
 printf("%u SIU cases passed (64 individual sources + 100000 random snapshots)\n",cases);
}
