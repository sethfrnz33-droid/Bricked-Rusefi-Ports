#include "scheduler.h"
#include <cassert>
#include <cstdio>
#include <random>
using namespace mpc5xx;
int main(){
 TickScheduler s; DueEvents e{}; e.mask=123;
 assert(!s.poll(0,e)&&e.mask==123&&!s.arm(0,1)&&!s.cancel(0)&&s.nextDelay()==0);
 uint64_t now=UINT64_MAX-50, ref=0; s.begin(now);
 assert(!s.arm(8,1)&&!s.arm(0,0)&&!s.cancel(8));
 assert(s.arm(0,1,1)); assert(s.poll(now+UINT32_MAX,e));
 assert(e.mask==1&&e.count[0]==UINT32_MAX&&s.nextDelay()==1);
 now+=UINT32_MAX; assert(!s.poll(now+uint64_t(UINT32_MAX)+1,e)&&e.count[0]==UINT32_MAX);
 assert(s.cancel(0)); assert(s.nextDelay()==0); s.begin(now);
 struct Model {uint64_t deadline=0;uint32_t period=0;bool active=false;} m[8];
 std::mt19937 rng(561);
 for(unsigned n=0;n<100000;++n){
   unsigned i=rng()%8; unsigned op=rng()%4;
   if(op==0){uint32_t d=1+rng()%100000,p=rng()%2?1+rng()%100000:0;assert(s.arm(i,d,p));m[i]={ref+d,p,true};}
   else if(op==1){assert(s.cancel(i));m[i].active=false;}
   uint32_t dt=n%1000==0?UINT32_MAX:rng()%200000;now+=dt;ref+=dt;
   assert(s.poll(now,e));uint32_t mask=0,best=0;
   for(unsigned k=0;k<8;++k){uint32_t count=0;auto& x=m[k];
     if(x.active&&x.deadline<=ref){mask|=1u<<k;count=1;
       if(x.period){count+=uint32_t((ref-x.deadline)/x.period);x.deadline+=uint64_t(count)*x.period;}
       else x.active=false;
     }
     assert(e.count[k]==count);
     if(x.active){uint32_t d=uint32_t(x.deadline-ref);if(!best||d<best)best=d;}
   }
   assert(e.mask==mask&&s.nextDelay()==best);
 }
 printf("100000 scheduler rounds, 800000 slot checks; rollover and maximum interval passed; scheduler=%zu bytes, events=%zu bytes (host)\n",sizeof(s),sizeof(e));
}
