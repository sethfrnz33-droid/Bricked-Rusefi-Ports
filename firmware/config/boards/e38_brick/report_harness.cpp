/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "diagnostic_report.h"
extern "C" bool e38_diag_report(e38::DiagnosticReport&);
extern "C" {
volatile uint32_t lab_initialized=0x45333833u;
volatile uint32_t lab_zero[4];
volatile uint32_t lab_result;
void e38_lab_main(){
    e38::DiagnosticReport report{};
    uint32_t result=0;
    if (e38_diag_report(report) && e38::decodeReport(report,result))
        lab_result=(result<<1) | (lab_initialized==0x45333833u && !lab_zero[0] && !lab_zero[1] && !lab_zero[2] && !lab_zero[3]);
}
}
