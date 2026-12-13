/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include "scheduler.h"
#include <stdint.h>
namespace mpc5xx {
struct ServiceResult { DueEvents due; uint32_t reload; };
// Non-actuating timer service. Single owner; foreground/ISR serialization
// is the caller's responsibility. No hardware registers accessed here.
class TimerService {
    TickScheduler scheduler_{};
    uint32_t maintenance_=0;
    bool started_=false;
public:
    bool begin(uint64_t now,uint32_t maintenance);
    bool arm(unsigned slot,uint32_t delay,uint32_t period=0);
    bool cancel(unsigned slot);
    bool service(uint64_t now,ServiceResult& result);
};
}
