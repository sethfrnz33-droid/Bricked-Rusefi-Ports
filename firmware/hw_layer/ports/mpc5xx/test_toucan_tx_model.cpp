/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "toucan_tx_model.h"
#include <cassert>
#include <cstdio>
struct Model {
    unsigned base,code,n=0,reads=0;
    uint16_t addr[9]{},val[9]{};
    bool pending=true;
    uint16_t read16(unsigned a){++reads;if(a==0x24)return pending?uint16_t(1u<<((base-0x80)/16)):0;assert(a==base);return uint16_t(code<<4); }
    void write16(unsigned a,uint16_t v){assert(n<9);addr[n]=a;val[n++]=v;}
};
int main(){
    unsigned cases=0,submitted=0;
    for(unsigned slot=0;slot<16;++slot)for(unsigned code=0;code<16;++code)
    for(unsigned len=0;len<16;++len)for(unsigned flags=0;flags<4;++flags){
        Model m{0x80+16*slot,code};
        mpc5xx::CanFrame f{flags&1?0x1234567u:0x321u,uint8_t(len),bool(flags&1),bool(flags&2),{0,1,2,3,4,5,6,7}};
        auto result=mpc5xx::submitTxModel(m,slot,f);
        if(len>8||f.remote){assert(result==mpc5xx::TxResult::Invalid&&!m.reads&&!m.n);}
        else if(code!=8){assert(result==mpc5xx::TxResult::Busy&&m.reads==1&&!m.n);}
        else {
            assert(result==mpc5xx::TxResult::Submitted&&m.reads==2&&m.n==9);
            assert(m.addr[0]==m.base&&m.val[0]==0x80);
            assert(m.addr[1]==m.base+2&&m.addr[2]==m.base+4);
            mpc5xx::CanWords w{m.val[1],m.val[2],{m.val[3],m.val[4],m.val[5],m.val[6]}};
            mpc5xx::CanFrame decoded{};assert(mpc5xx::decodeCan(len,w,decoded));
            assert(decoded.id==f.id&&decoded.extended==f.extended&&decoded.length==len);
            for(unsigned i=0;i<4;++i)assert(m.addr[3+i]==m.base+6+2*i);
            for(unsigned i=0;i<8;++i)assert(decoded.data[i]==(i<len?f.data[i]:0));
            assert(m.addr[7]==0x24&&m.val[7]==uint16_t(~(1u<<slot)));
            assert(m.addr[8]==m.base&&m.val[8]==(0xc0|len));++submitted;
        }
        ++cases;
    }
    Model m{0x80,8};mpc5xx::CanFrame f{0x800,8,false,false,{}};
    assert(mpc5xx::submitTxModel(m,0,f)==mpc5xx::TxResult::Invalid);
    f.id=1;assert(mpc5xx::submitTxModel(m,16,f)==mpc5xx::TxResult::Invalid&&!m.n&&!m.reads);
    Model clean{0x80,8};clean.pending=false;
    assert(mpc5xx::submitTxModel(clean,0,f)==mpc5xx::TxResult::Submitted&&clean.reads==2&&clean.n==8&&clean.addr[7]==0x80);
    printf("%u model cases; %u submissions; 2 invalid cases passed\n",cases,submitted);
}
