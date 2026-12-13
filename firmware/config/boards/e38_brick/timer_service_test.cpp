#include "timer_service.h"
#include <cassert>
#include <cstdio>
#include <random>
#include <cstring>
using namespace mpc5xx;
int main(){
 TimerService s; ServiceResult r{}; r.reload=42; r.due.mask=9;
 assert(!s.service(0,r)&&r.reload==42&&r.due.mask==9);
 assert(!s.begin(0,0)&&!s.begin(0,0x80000001u)&&!s.arm(0,1)&&!s.cancel(0));
 std::mt19937 gen(561); unsigned count=0;
 for(uint32_t maintenance:{1u,7u,1000u,0x80000000u}){
  uint64_t now=UINT64_MAX-100, ref=0; assert(s.begin(now,maintenance));
  struct Model {uint64_t deadline=0;uint32_t period=0;bool active=false;} m[8];
  assert(s.service(now,r)&&r.reload==maintenance-1&&r.due.mask==0);
  for(unsigned n=0;n<25000;++n){
   unsigned i=gen()%8,op=gen()%4;
   if(op==0){uint32_t d=1+gen()%100000,p=gen()%2?1+gen()%100000:0;assert(s.arm(i,d,p));m[i]={ref+d,p,true};}
   else if(op==1){assert(s.cancel(i));m[i].active=false;}
   if(n%1000==0){ServiceResult prev=r;assert(!s.service(now+uint64_t(UINT32_MAX)+1,r));assert(std::memcmp(&r,&prev,sizeof(r))==0);assert(!s.begin(now,0));}
   uint32_t dt=n%1000==0?UINT32_MAX:gen()%200000; now+=dt;ref+=dt;
   assert(s.service(now,r)); uint32_t mask=0,best=maintenance;
   for(unsigned k=0;k<8;++k){uint32_t c=0;auto& x=m[k];
    if(x.active&&x.deadline<=ref){mask|=1u<<k;c=1;if(x.period){c+=uint32_t((ref-x.deadline)/x.period);x.deadline+=uint64_t(c)*x.period;}else x.active=false;}
    assert(r.due.count[k]==c);
    if(x.active&&x.deadline-ref<best)best=uint32_t(x.deadline-ref);
   }
   assert(r.due.mask==mask&&r.reload==best-1);++count;
  }
 }
 printf("%u service rounds, %u slot comparisons passed; state size %zu, result %zu (host)\n",count,count*8,sizeof(s),sizeof(r));
}
