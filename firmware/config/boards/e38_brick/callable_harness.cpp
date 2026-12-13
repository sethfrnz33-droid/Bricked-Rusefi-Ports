/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdint.h>
extern "C" uint32_t e38_diag_callable();
extern "C" {
volatile uint32_t lab_initialized=0x45333833u;
volatile uint32_t lab_zero[4];
volatile uint32_t lab_result;
void e38_lab_main(){
    const uint32_t result=e38_diag_callable();
    lab_result=(result<<1) | (lab_initialized==0x45333833u && !lab_zero[0] && !lab_zero[1] && !lab_zero[2] && !lab_zero[3]);
}
}
