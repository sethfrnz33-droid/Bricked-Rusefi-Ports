/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "decrementer.h"
extern "C" uint32_t mpc5xx_dec_read() { return mpc5xx::readDecrementer(); }
extern "C" bool mpc5xx_dec_arm(uint32_t next, uint32_t maintenance) {
    mpc5xx::TimerPlan p;
    if (!mpc5xx::planDecrementer(next,maintenance,p)) return false;
    mpc5xx::loadDecrementer(p.reload);
    return true;
}
