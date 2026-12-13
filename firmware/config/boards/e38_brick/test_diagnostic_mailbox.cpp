/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "diagnostic_mailbox.h"
#include <cassert>
#include <cstdio>
struct Fake {
    unsigned slot=0,code=2,len=4,reads=0,writes=0,tests=0,sends=0;
    bool flag=true,locked=false;
    uint16_t read16(unsigned off) {
        ++reads;
        unsigned b=0x80+16*slot;
        if(off==0x24) return flag?uint16_t(1u<<slot):0;
        if(off==b) { locked=!(code<8&&(code&1)); return uint16_t(code*16+len); }
        if(off==0x0a) { assert(locked);locked=false;return 0; }
        assert(locked);
        if(off==b+2)return 0xc000;
        if(off==b+4)return 0;
        if(off==b+6)return 0x4533;
        if(off==b+8)return 0x3801;
        return 0;
    }
    void write16(unsigned off,uint16_t value) {assert(locked&&off==0x24&&value==uint16_t(~(1u<<slot)));++writes;flag=false;}
};
bool send(void* p,const mpc5xx::CanFrame& f) {
    auto& x=*static_cast<Fake*>(p);++x.sends;
    assert(!x.locked&&f.id==0x601&&f.length==8&&!f.extended&&!f.remote);
    e38::DiagnosticReport report{};for(unsigned i=0;i<8;++i)report.bytes[i]=f.data[i];
    uint32_t r=0;assert(e38::decodeReport(report,r)&&r==31);return true;
}
uint32_t selfTest(void* p) {auto& x=*static_cast<Fake*>(p);assert(!x.locked);++x.tests;return 31;}
int main() {
    unsigned cases=0;
    for(unsigned slot=0;slot<16;++slot)for(unsigned code=0;code<16;++code)for(unsigned len=0;len<16;++len)for(unsigned flag=0;flag<2;++flag) {
        Fake f;f.slot=slot;f.code=code;f.len=len;f.flag=flag;
        e38::DiagnosticMailbox<Fake> s{f,slot,send,selfTest,&f};
        auto result=s.run(0x600,0x601,3);
        bool valid=flag&&code==2&&len==4;
        bool idle=!flag||(code<8&&(code&1))||(code==2&&len<=8&&len!=4);
        assert(result==(valid?e38::SessionState::Finished:idle?e38::SessionState::BudgetExpired:e38::SessionState::TransportError));
        assert(f.tests==unsigned(valid)&&f.sends==unsigned(valid)&&!f.locked);
        assert(f.writes==unsigned(flag&&(code==2||code==6)));
        ++cases;
    }
    Fake f;e38::DiagnosticMailbox<Fake> s{f,16,send,selfTest,&f};assert(s.run(0x600,0x601,3)==e38::SessionState::TransportError&&!f.reads);
    std::printf("%u mailbox/session cases passed, plus invalid slot\n",cases);
}
