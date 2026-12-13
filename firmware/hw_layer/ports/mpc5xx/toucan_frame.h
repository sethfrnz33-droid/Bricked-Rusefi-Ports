/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
namespace mpc5xx {
// Logical CAN frame and mailbox words, not a volatile register overlay.
struct CanFrame { uint32_t id; uint8_t length; bool extended, remote; uint8_t data[8]; };
struct CanWords { uint16_t high, low, payload[4]; };
inline bool encodeCan(const CanFrame& f, CanWords& w) {
    if (f.length>8 || f.id>(f.extended?0x1fffffffu:0x7ffu)) return false;
    w.high=f.extended?uint16_t(((f.id>>18)<<5)|0x18u|((f.id>>15)&7u)):uint16_t((f.id<<5)|(f.remote?0x10u:0u));
    w.low=f.extended?uint16_t(((f.id&0x7fffu)<<1)|(f.remote?1u:0u)):0;
    for(unsigned i=0;i<4;++i) {
        unsigned j=i*2;
        w.payload[i]=uint16_t((!f.remote&&j<f.length?uint16_t(f.data[j])<<8:0u)|(!f.remote&&j+1<f.length?f.data[j+1]:0u));
    }
    return true;
}
// Decode a stable receive snapshot after the actual driver has acquired it.
// For standard frames ID_LOW is the captured full timestamp, not ID bits.
inline bool decodeCan(uint16_t cs,const CanWords& w,CanFrame& f) {
    uint8_t len=cs&15u; if(len>8) return false;
    bool ext=(w.high&8u)!=0;
    f.id=ext?((uint32_t(w.high>>5)<<18)|(uint32_t(w.high&7u)<<15)|(w.low>>1)):(w.high>>5);
    f.length=len; f.extended=ext; f.remote=ext?(w.low&1u)!=0:(w.high&0x10u)!=0;
    for(unsigned i=0;i<8;++i) f.data[i]=!f.remote&&i<len?uint8_t(w.payload[i/2]>>(i%2?0:8)):0;
    return true;
}
}
