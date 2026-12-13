/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "diagnostic_session.h"
#include <cassert>
#include <cstdio>
using namespace e38;
using mpc5xx::CanFrame;
struct Fixture {
    CanFrame frame{0x600,4,false,false,{0x45,0x33,0x38,1}};
    unsigned polls=0, calls=0, sent=0, idle=0;
    int status=1; bool sendOk=true; uint32_t result=31;
};
int receive(void* p,CanFrame& f) { auto& x=*static_cast<Fixture*>(p); ++x.polls; if(x.polls<=x.idle)return 0; f=x.frame;return x.status; }
bool send(void* p,const CanFrame& f) { auto& x=*static_cast<Fixture*>(p); ++x.sent;assert(f.id==0x601 && !f.extended && !f.remote && f.length==8); DiagnosticReport r{};for(unsigned i=0;i<8;++i)r.bytes[i]=f.data[i];uint32_t v=99;assert(decodeReport(r,v)&&v==x.result);return x.sendOk; }
uint32_t test(void* p) { auto& x=*static_cast<Fixture*>(p);++x.calls;return x.result; }
SessionState run(Fixture& x,unsigned budget=4) {return runDiagnosticSession({&x,receive,send,test},0x600,0x601,budget);}
int main() {
    for(unsigned mask=0;mask<32;++mask)for(unsigned idle=0;idle<4;++idle){Fixture x;x.result=mask;x.idle=idle;assert(run(x)==SessionState::Finished&&x.polls==idle+1&&x.calls==1&&x.sent==1);}
    unsigned rejected=0;
    for(unsigned i=0;i<4;++i)for(unsigned v=0;v<256;++v){Fixture x;if(x.frame.data[i]==v)continue;x.frame.data[i]=v;assert(run(x)==SessionState::BudgetExpired&&x.calls==0&&x.sent==0&&x.polls==4);++rejected;}
    for(unsigned id=0;id<2048;++id){if(id==0x600)continue;Fixture x;x.frame.id=id;assert(run(x)==SessionState::BudgetExpired&&x.calls==0&&x.sent==0);++rejected;}
    for(unsigned l=0;l<16;++l){if(l==4)continue;Fixture x;x.frame.length=l;assert(run(x)==SessionState::BudgetExpired&&x.calls==0&&x.sent==0);++rejected;}
    for(unsigned flags=1;flags<4;++flags){Fixture x;x.frame.extended=flags&1;x.frame.remote=flags&2;assert(run(x)==SessionState::BudgetExpired&&x.calls==0&&x.sent==0);++rejected;}
    Fixture x;x.status=-1;assert(run(x)==SessionState::TransportError&&x.calls==0);x={};x.result=32;assert(run(x)==SessionState::TransportError&&x.sent==0);x={};x.sendOk=false;assert(run(x)==SessionState::TransportError&&x.sent==1);x={};assert(run(x,0)==SessionState::BudgetExpired&&x.polls==0);
    assert(runDiagnosticSession({},0x600,0x601,4)==SessionState::TransportError);
    std::printf("128 valid sessions, %u rejected frame variants, 5 fault/budget tests passed\n",rejected);
}
