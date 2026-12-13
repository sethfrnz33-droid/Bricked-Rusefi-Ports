/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "siu_interrupt.h"
namespace mpc5xx {
IrqSelection selectSiu(const SiuSnapshot& s) {
    uint32_t a=s.pending0&s.mask0;
    if (!s.enhanced) a&=0xffff0000u;
    const uint32_t b=s.enhanced ? s.pending1&s.mask1&0xffff0000u : 0;
    if (!a&&!b) return {IrqStatus::None,255};
    const unsigned i=a?unsigned(__builtin_clz(a)):32u+unsigned(__builtin_clz(b));
    // SIVEC is a snapshot of the highest unmasked source; reject mismatches.
    if ((s.sivec>>24)!=i*4u) return {IrqStatus::Inconsistent,255};
    return {IrqStatus::Ready,uint8_t(i)};
}
IrqSource describeSiu(bool enhanced,uint8_t i) {
    if (!enhanced) {
        if(i>=16)return {IrqSource::Invalid,255};
        return {i%2?IrqSource::Level:IrqSource::External,uint8_t(i/2)};
    }
    if(i>=48)return {IrqSource::Invalid,255};
    const unsigned group=i/6, sub=i%6;
    if(sub==0)return {IrqSource::External,uint8_t(group)};
    if(sub==1)return {IrqSource::Level,uint8_t(group)};
    return {IrqSource::Imb,uint8_t(group*4+sub-2)};
}
}
