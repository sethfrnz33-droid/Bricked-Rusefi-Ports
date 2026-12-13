/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
#include <stddef.h>
namespace mpc5xx {
// Caller provides verified, accessible, non-overlapping regions (except
// data load == data run, which is permitted). No peripheral IO is performed.
void initializeSections(const uint8_t* load, uint8_t* data, size_t dataSize,
                        uint8_t* bss, size_t bssSize);
// Stack watermark is for an inactive stack only, never the currently live stack.
void fillStack(uint8_t* low, size_t bytes, uint8_t marker);
size_t untouchedStack(const uint8_t* low, size_t bytes, uint8_t marker);
// Accumulates exact fractional microseconds across 32-bit polling intervals.
// All callers must serialize access; not an ISR-safe shared clock.
class Uptime {
    uint64_t previous_ = 0, micros_ = 0;
    uint32_t rate_ = 0, fraction_ = 0;
public:
    bool begin(uint64_t ticks, uint32_t rate);
    bool update(uint64_t ticks);
    uint64_t micros() const { return micros_; }
    uint32_t fraction() const { return fraction_; }
};
}
