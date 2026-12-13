/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "qspi_loopback.h"
struct ModelIO {
    void* ctx;
    uint16_t (*r16)(void*,unsigned); uint8_t (*r8)(void*,unsigned);
    void (*w16)(void*,unsigned,uint16_t); void (*w8)(void*,unsigned,uint8_t);
    uint16_t read16(unsigned a){return r16(ctx,a);} uint8_t read8(unsigned a){return r8(ctx,a);}
    void write16(unsigned a,uint16_t v){w16(ctx,a,v);} void write8(unsigned a,uint8_t v){w8(ctx,a,v);}
};
extern "C" mpc5xx::QspiResult mpc5xx_qspi_model_loopback(ModelIO* io,const uint16_t* words,unsigned count,unsigned budget){
    if(!io||!io->r16||!io->r8||!io->w16||!io->w8)return mpc5xx::QspiResult::Invalid;
    return mpc5xx::qspiLoopback(*io,words,count,budget);
}
