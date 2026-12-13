/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "runtime.h"
#include "timer_service.h"
#include "siu_interrupt.h"
#include "toucan_frame.h"
#include "toucan_timing.h"
// Callable laboratory diagnostic: no MMIO, global writes, or device commands.
// Caller must supply a valid PPC ABI stack and mapped code. Not a loader entry.
// Bits 0..4: uptime, scheduler, interrupt selector, codec, bit timing.
extern "C" uint32_t e38_diag_callable() {
    uint32_t result=0;
    mpc5xx::Uptime time;
    if (time.begin(0,3) && time.update(1) && time.update(2) && time.update(3) && time.micros()==1000000u) result|=1;
    mpc5xx::TimerService service;
    mpc5xx::ServiceResult due;
    if (service.begin(0,100) && service.arm(0,3,3) && service.service(10,due) && due.due.mask==1 && due.due.count[0]==3 && due.reload==1) result|=2;
    const mpc5xx::SiuSnapshot irq{0x40000000u,0xffffffffu,0,0,0x04000000u,false};
    auto pick=mpc5xx::selectSiu(irq);
    if (pick.status==mpc5xx::IrqStatus::Ready && pick.index==1) result|=4;
    mpc5xx::CanFrame tx{0x123,2,false,false,{0x12,0x34}}, rx;
    mpc5xx::CanWords words;
    if (mpc5xx::encodeCan(tx,words) && mpc5xx::decodeCan(2,words,rx) && rx.id==tx.id && rx.length==2 && rx.data[0]==0x12 && rx.data[1]==0x34) result|=8;
    mpc5xx::CanTiming timing{};
    if (mpc5xx::planCanTiming(40000000,500000,875,1,1,timing) && unsigned(timing.divisor)*(1+timing.prop+timing.phase1+timing.phase2)==80) result|=16;
    return result;
}
