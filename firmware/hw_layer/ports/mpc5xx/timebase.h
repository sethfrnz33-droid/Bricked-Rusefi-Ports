/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>

namespace mpc5xx {
// Frequency is the measured/configured timebase rate, not the CPU clock.
// A zero rate is invalid; no default is assumed.
struct TimebaseSample { uint32_t upper; uint32_t lower; };

template<class ReadUpper, class ReadLower>
inline TimebaseSample coherentSample(ReadUpper upper, ReadLower lower) {
    for (;;) {
        const uint32_t hi = upper();
        const uint32_t lo = lower();
        if (hi == upper()) return {hi, lo};
    }
}

#if defined(__powerpc__) && !defined(__powerpc64__)
inline TimebaseSample readTimebase() {
    return coherentSample([] { uint32_t v; __asm__ volatile("mftbu %0" : "=r"(v)); return v; },
                          [] { uint32_t v; __asm__ volatile("mftb %0" : "=r"(v)); return v; });
}
#endif

inline uint64_t ticks(TimebaseSample s) {
    return (uint64_t(s.upper) << 32) | s.lower;
}

inline uint64_t elapsedTicks(TimebaseSample start, TimebaseSample end) {
    return ticks(end) - ticks(start);
}

// Exact floor conversion for a 32-bit tick interval. Avoids a dependency on
// compiler-provided 64-bit division routines in freestanding MPC5xx builds.
inline bool intervalMicros(uint32_t delta, uint32_t rateHz, uint64_t& result) {
    if (rateHz == 0) return false;
    const uint64_t numerator = uint64_t(delta) * 1000000u;
    uint64_t quotient = 0, remainder = 0;
    for (int bit = 51; bit >= 0; --bit) {
        remainder = (remainder << 1) | ((numerator >> bit) & 1u);
        if (remainder >= rateHz) {
            remainder -= rateHz;
            quotient |= uint64_t(1) << bit;
        }
    }
    result = quotient;
    return true;
}
} // namespace mpc5xx
