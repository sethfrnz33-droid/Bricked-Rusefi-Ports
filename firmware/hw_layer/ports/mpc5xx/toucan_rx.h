/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include "toucan_frame.h"
namespace mpc5xx {
enum class RxStatus : uint8_t { Invalid, Empty, Busy, Unexpected, Malformed, Frame, Overrun };
struct RxResult { CanFrame frame; uint16_t timestamp; bool fullTimestamp; };
// IO is an injected register interface, not a physical binding. Caller owns
// the initialized receive mailbox and serializes all controller access.
// No TX initiation, active CS writes, or controller initialization here.
template<class IO>
RxStatus receiveMailbox(IO& io,unsigned slot,RxResult& out) {
    if(slot>=16) return RxStatus::Invalid;
    const uint16_t bit=uint16_t(1u<<slot);
    if(!(io.read16(0x24)&bit)) return RxStatus::Empty;
    const unsigned base=0x80+16*slot;
    const uint16_t cs=io.read16(base);
    const unsigned code=(cs>>4)&15u;
    if(code==1||code==3||code==5||code==7) return RxStatus::Busy;
    if(code!=2&&code!=6) { (void)io.read16(0x0a); return RxStatus::Unexpected; }
    CanWords w{};
    w.high=io.read16(base+2); w.low=io.read16(base+4);
    for(unsigned i=0;i<4;++i) w.payload[i]=io.read16(base+6+2*i);
    // Clear only this observed flag before unlocking; queued new frames may
    // then set a fresh flag. Other flags are written as ones, not cleared.
    io.write16(0x24,uint16_t(~bit));
    (void)io.read16(0x0a);
    if(!decodeCan(cs,w,out.frame)) return RxStatus::Malformed;
    out.fullTimestamp=!out.frame.extended;
    out.timestamp=out.fullTimestamp?w.low:uint16_t(cs>>8);
    return code==6?RxStatus::Overrun:RxStatus::Frame;
}
}
