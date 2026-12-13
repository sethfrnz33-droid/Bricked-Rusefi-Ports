/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
namespace mpc5xx {
// Fixed-capacity, cooperative tick scheduler. Caller serializes access.
// No MMIO, interrupt enabling, callbacks or actuator operations.
struct DueEvents { uint32_t count[8]; uint32_t mask; };
class TickScheduler {
    struct Slot { uint32_t remaining, period; };
    Slot slots_[8]{};
    uint64_t last_=0;
    bool started_=false;
public:
    void begin(uint64_t now);
    bool arm(unsigned slot, uint32_t delay, uint32_t period = 0);
    bool cancel(unsigned slot);
    bool poll(uint64_t now, DueEvents& events);
    // 0 means no active deadlines. A real timer driver must handle its own limits.
    uint32_t nextDelay() const;
};
}
