/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "timer_service.h"
#include "decrementer.h"
namespace mpc5xx {
bool TimerService::begin(uint64_t now,uint32_t maintenance){
    TimerPlan p;
    if(!planDecrementer(0,maintenance,p)) return false;
    scheduler_.begin(now); maintenance_=maintenance; started_=true; return true;
}
bool TimerService::arm(unsigned slot,uint32_t delay,uint32_t period){
    return started_ && scheduler_.arm(slot,delay,period);
}
bool TimerService::cancel(unsigned slot){return started_ && scheduler_.cancel(slot);}
bool TimerService::service(uint64_t now,ServiceResult& result){
    if(!started_ || !scheduler_.poll(now,result.due)) return false;
    TimerPlan p;
    // maintenance_ is validated by begin and never changed elsewhere.
    if(!planDecrementer(scheduler_.nextDelay(),maintenance_,p)) return false;
    result.reload=p.reload; return true;
}
}
