/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "toucan_frame.h"
extern "C" bool mpc5xx_can_encode(const mpc5xx::CanFrame* f,mpc5xx::CanWords* w) { return f&&w&&mpc5xx::encodeCan(*f,*w); }
extern "C" bool mpc5xx_can_decode(uint16_t cs,const mpc5xx::CanWords* w,mpc5xx::CanFrame* f) { return f&&w&&mpc5xx::decodeCan(cs,*w,*f); }
