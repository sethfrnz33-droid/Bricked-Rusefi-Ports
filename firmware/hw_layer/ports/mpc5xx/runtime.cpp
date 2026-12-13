/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "runtime.h"
namespace mpc5xx {
void initializeSections(const uint8_t* load, uint8_t* data, size_t dataSize,
                        uint8_t* bss, size_t bssSize) {
    if (load != data) for (size_t i=0; i<dataSize; ++i) data[i]=load[i];
    for (size_t i=0; i<bssSize; ++i) bss[i]=0;
}
void fillStack(uint8_t* low, size_t bytes, uint8_t marker) {
    for (size_t i=0;i<bytes;++i) low[i]=marker;
}
size_t untouchedStack(const uint8_t* low, size_t bytes, uint8_t marker) {
    size_t i=0; while (i<bytes && low[i]==marker) ++i; return i;
}
bool Uptime::begin(uint64_t ticks, uint32_t rate) {
    if (!rate) return false;
    previous_=ticks; micros_=0; rate_=rate; fraction_=0; return true;
}
bool Uptime::update(uint64_t ticks) {
    const uint64_t delta=ticks-previous_;
    if (!rate_ || delta>UINT32_MAX) return false;
    const uint64_t numerator=delta*1000000u+fraction_;
    uint64_t q=0, r=0;
    // max numerator < 2^52 for all 32-bit deltas/rates
    for (int bit=51;bit>=0;--bit) {
        r=(r<<1)|((numerator>>bit)&1u);
        if(r>=rate_) { r-=rate_; q|=uint64_t(1)<<bit; }
    }
    if (UINT64_MAX-micros_<q) return false;
    micros_+=q; fraction_=uint32_t(r); previous_=ticks; return true;
}
}
