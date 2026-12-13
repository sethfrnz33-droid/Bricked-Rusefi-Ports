/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "toucan_timing.h"
extern "C" bool mpc5xx_can_timing(uint32_t hz,uint32_t rate,uint16_t sample,uint8_t prop,uint8_t sjw,mpc5xx::CanTiming* out) {
    return out && mpc5xx::planCanTiming(hz,rate,sample,prop,sjw,*out);
}
