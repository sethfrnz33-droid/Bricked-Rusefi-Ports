/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
namespace mpc5xx {
// Offline/internal-loopback transport only. No external chip selects or
// companion messages. IO is an injected register model, never a MMIO binding.
enum class QspiResult : uint8_t { Ok, Invalid, Busy, Timeout, Fault, Mismatch };
template<class IO>
QspiResult qspiLoopback(IO& io, const uint16_t* words, unsigned count, unsigned budget) {
    if (!words || !count || count>32 || !budget) return QspiResult::Invalid;
    if (io.read16(0x1a)&0x8000u) return QspiResult::Busy;
    // Require already configured internal loopback, master, 16-bit mode.
    const uint16_t c=io.read16(0x18);
    if (!(c&0x8000u) || (c&0x3c00u) || (c&255u)<2 || io.read8(0x1e)!=4) return QspiResult::Invalid;
    const uint8_t old=io.read8(0x1f);
    if(old&0x60u) return QspiResult::Fault;
    if(old&0x80u) io.write8(0x1f,0x7fu);
    for(unsigned i=0;i<count;++i){
        io.write16(0x180+2*i,words[i]);
        io.write8(0x1c0+i,0x4fu); // 16-bit, select field all ones (model only)
    }
    io.write16(0x1c,uint16_t((count-1)<<8));
    io.write16(0x1a,uint16_t(io.read16(0x1a)|0x8000u));
    for(unsigned i=0;i<budget;++i){
        const uint8_t s=io.read8(0x1f);
        if(s&0x60u) return QspiResult::Fault;
        if(!(s&0x80u)) continue;
        if((s&31u)!=count-1 || (io.read16(0x1a)&0x8000u)) return QspiResult::Fault;
        bool equal=true;
        for(unsigned j=0;j<count;++j) if(io.read16(0x140+2*j)!=words[j]) equal=false;
        io.write8(0x1f,0x7fu);
        return equal?QspiResult::Ok:QspiResult::Mismatch;
    }
    // Timeout is not an abort. Caller must discard/reset the isolated model.
    return QspiResult::Timeout;
}
}
