/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include "toucan_frame.h"
namespace mpc5xx {
// Isolated register model only; no physical MMIO binding. Caller supplies an
// exclusively owned inactive transmit mailbox. Never abort an active mailbox.
enum class TxResult : uint8_t { Invalid, Busy, Submitted };
template<class IO>
TxResult submitTxModel(IO& io,unsigned slot,const CanFrame& frame) {
    CanWords words{};
    if(slot>=16 || frame.remote || !encodeCan(frame,words)) return TxResult::Invalid;
    unsigned base=0x80+slot*16;
    if(((io.read16(base)>>4)&15u)!=8u) return TxResult::Busy;
    io.write16(base,0x80);
    io.write16(base+2,words.high);
    io.write16(base+4,words.low);
    for(unsigned i=0;i<4;++i) io.write16(base+6+2*i,words.payload[i]);
    const uint16_t bit=uint16_t(1u<<slot);
    if(io.read16(0x24)&bit) io.write16(0x24,uint16_t(~bit));
    io.write16(base,uint16_t(0xc0u|frame.length));
    return TxResult::Submitted; // not evidence of delivery
}
}
