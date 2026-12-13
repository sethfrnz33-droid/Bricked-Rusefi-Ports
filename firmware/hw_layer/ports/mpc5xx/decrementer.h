/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
namespace mpc5xx {
// DEC signals on 0 -> -1, so N ticks requires loading N-1.
// Positive signed range only; cap long or idle waits to maintenance interval.
struct TimerPlan { uint32_t ticks, reload; };
inline bool planDecrementer(uint32_t next, uint32_t maintenance, TimerPlan& out) {
    if (!maintenance || maintenance > 0x80000000u) return false;
    const uint32_t delay = next && next < maintenance ? next : maintenance;
    out = {delay, delay-1};
    return true;
}
#if defined(__powerpc__) && !defined(__powerpc64__)
// Privileged CPU access; caller must own DEC, serialize rearming, and
// establish clock and exception handling before using this operation.
inline uint32_t readDecrementer() {
    uint32_t v; __asm__ volatile("mfdec %0" : "=r"(v)); return v;
}
inline void loadDecrementer(uint32_t reload) {
    __asm__ volatile("mtdec %0" :: "r"(reload) : "memory");
}
#endif
}
