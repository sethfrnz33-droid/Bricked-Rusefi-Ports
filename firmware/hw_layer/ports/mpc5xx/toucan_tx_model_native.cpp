/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "toucan_tx_model.h"
struct ModelCallbacks {
    void* context;
    uint16_t (*read)(void*,unsigned);
    void (*write)(void*,unsigned,uint16_t);
    uint16_t read16(unsigned off){return read(context,off);}
    void write16(unsigned off,uint16_t val){write(context,off,val);}
};
extern "C" mpc5xx::TxResult lab_tx_model(ModelCallbacks& io,unsigned slot,const mpc5xx::CanFrame& frame){
    if(!io.read||!io.write)return mpc5xx::TxResult::Invalid;
    return mpc5xx::submitTxModel(io,slot,frame);
}
