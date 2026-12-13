/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "runtime.h"
// Inert lab results, no ECU I/O. Volatile makes the startup checks observable.
extern "C" {
volatile uint32_t lab_initialized = 0x45333833u;
volatile uint32_t lab_zero[4];
volatile uint32_t lab_result;
void e38_lab_main() {
    bool ok = lab_initialized == 0x45333833u;
    for (unsigned i=0;i<4;++i) ok = ok && lab_zero[i]==0;
    mpc5xx::Uptime time;
    ok = ok && time.begin(0, 3) && time.update(1) && time.update(2) && time.update(3);
    ok = ok && time.micros()==1000000u && time.fraction()==0;
    lab_result = ok ? 0x600d600du : 0xbad00001u;
}
}
