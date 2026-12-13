/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "runtime.h"
#include "timer_service.h"
#include "siu_interrupt.h"
#include "toucan_frame.h"
#include "toucan_timing.h"
// Synthetic, non-actuating diagnostics only. No MMIO, CAN transmissions,
// interrupt enable, watchdog, flash access, or peripheral initialization.
extern "C" {
volatile uint32_t lab_initialized = 0x45333833u;
volatile uint32_t lab_zero[4];
volatile uint32_t lab_result;
void e38_lab_main() {
    uint32_t result=0;
    if (lab_initialized==0x45333833u && !lab_zero[0] && !lab_zero[1] && !lab_zero[2] && !lab_zero[3]) result|=1;
    mpc5xx::Uptime time;
    if (time.begin(0,3) && time.update(1) && time.update(2) && time.update(3) && time.micros()==1000000u) result|=2;
    mpc5xx::TimerService service;
    mpc5xx::ServiceResult due;
    if (service.begin(0,100) && service.arm(0,3,3) && service.service(10,due) && due.due.mask==1 && due.due.count[0]==3 && due.reload==1) result|=4;
    const mpc5xx::SiuSnapshot irq{0x40000000u,0xffffffffu,0,0,0x04000000u,false};
    auto pick=mpc5xx::selectSiu(irq);
    if (pick.status==mpc5xx::IrqStatus::Ready && pick.index==1) result|=8;
    mpc5xx::CanFrame tx{0x123,2,false,false,{0x12,0x34}}, rx;
    mpc5xx::CanWords words;
    if (mpc5xx::encodeCan(tx,words) && mpc5xx::decodeCan(2,words,rx) && rx.id==tx.id && rx.length==2 && rx.data[0]==0x12 && rx.data[1]==0x34) result|=16;
    mpc5xx::CanTiming timing;
    // Synthetic frequency only; not the measured E38 board clock.
    if (mpc5xx::planCanTiming(40000000,500000,875,1,1,timing) && unsigned(timing.divisor)*(1+timing.prop+timing.phase1+timing.phase2)==80) result|=32;
    lab_result=result;
}
}
