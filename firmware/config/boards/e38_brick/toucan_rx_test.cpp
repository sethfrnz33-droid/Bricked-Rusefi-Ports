#include "toucan_rx.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
using namespace mpc5xx;
struct Fake {
    unsigned slot,code,len; bool ext,queued,locked=false;
    uint16_t flags,seen=0; unsigned reads=0,writes=0,stage=0;
    uint16_t read16(unsigned offset){
        ++reads; unsigned base=0x80+16*slot;
        if(offset==0x24){assert(stage==0);stage=1;seen=flags;return flags;}
        if(offset==base){assert(stage==1);stage=2;locked=!(code<8&&(code&1));return uint16_t(0xab00|(code<<4)|len);}
        if(offset==0x0a){assert(locked);assert(stage==2||stage==9);locked=false;stage=10;if(queued)flags|=uint16_t(1u<<slot);return 0;}
        assert(locked&&stage>=2&&stage<8&&offset==base+2+2*(stage-2));
        ++stage;
        if(offset==base+2)return ext?0xc6dd:0x2460;
        if(offset==base+4)return ext?0xe220:0x1234;
        return 0x1122;
    }
    void write16(unsigned offset,uint16_t value){assert(offset==0x24&&stage==8&&locked);assert(value==uint16_t(~(1u<<slot)));++writes;stage=9;flags&=uint16_t(~(seen&~value));}
};
int main(){unsigned n=0;
 for(unsigned slot=0;slot<16;++slot)for(unsigned code=0;code<16;++code)for(unsigned len=0;len<16;++len)for(bool ext:{false,true})for(bool queued:{false,true}){
  Fake f{slot,code,len,ext,queued,false,0xffff}; RxResult r{};r.frame.id=0xdeadbeef;r.timestamp=0xfedc;
  auto s=receiveMailbox(f,slot,r);uint16_t bit=uint16_t(1u<<slot);
  if(code<8&&(code&1)){assert(s==RxStatus::Busy&&f.reads==2&&!f.writes&&f.flags==0xffff);}
  else if(code!=2&&code!=6){assert(s==RxStatus::Unexpected&&f.reads==3&&!f.writes&&f.flags==0xffff);}
  else {assert(f.reads==9&&f.writes==1&&f.flags==uint16_t(queued?0xffff:0xffff^bit));
   if(len>8)assert(s==RxStatus::Malformed);else {assert(s==(code==6?RxStatus::Overrun:RxStatus::Frame));assert(r.frame.id==(ext?0x18daf110u:0x123u)&&r.frame.length==len&&r.frame.extended==ext&&!r.frame.remote);assert(r.timestamp==(ext?0xab:0x1234)&&r.fullTimestamp==!ext);for(unsigned i=0;i<8;++i)assert(r.frame.data[i]==(i<len?(i%2?0x22:0x11):0));}}
  if(s!=RxStatus::Frame&&s!=RxStatus::Overrun)assert(r.frame.id==0xdeadbeef&&r.timestamp==0xfedc);
  assert(!f.locked);++n;
 }
 for(unsigned slot=0;slot<16;++slot){Fake f{slot,2,8,false,false,false,uint16_t(0xffff^(1u<<slot))};RxResult r{};assert(receiveMailbox(f,slot,r)==RxStatus::Empty&&f.reads==1&&!f.writes);++n;}
 Fake f{0,2,8,false,false,false,0};RxResult r{};assert(receiveMailbox(f,16,r)==RxStatus::Invalid&&!f.reads&&!f.writes);
 printf("%u receive mailbox cases passed plus invalid slot\n",n);
}
