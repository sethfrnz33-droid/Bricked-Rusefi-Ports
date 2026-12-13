/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "toucan_rx.h"
// Compiled adapter for an injected register provider; no MMIO addresses.
struct Bus {
    void* context;
    uint16_t (*read)(void*,unsigned);
    void (*write)(void*,unsigned,uint16_t);
    uint16_t read16(unsigned offset){return read(context,offset);}
    void write16(unsigned offset,uint16_t value){write(context,offset,value);}
};
extern "C" mpc5xx::RxStatus mpc5xx_can_receive(void* context,uint16_t (*read)(void*,unsigned),void (*write)(void*,unsigned,uint16_t),unsigned slot,mpc5xx::RxResult* result){
    if(!read||!write||!result)return mpc5xx::RxStatus::Invalid;
    Bus bus{context,read,write}; return mpc5xx::receiveMailbox(bus,slot,*result);
}
