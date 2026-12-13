/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "timer_service.h"
#include "timebase.h"
// Callable from a future validated interrupt handler or polling loop.
// Only reads TB, no DEC writes; caller must account for service latency.
extern "C" bool mpc5xx_timer_service(mpc5xx::TimerService* service,mpc5xx::ServiceResult* result){
    return service && result && service->service(mpc5xx::ticks(mpc5xx::readTimebase()),*result);
}
