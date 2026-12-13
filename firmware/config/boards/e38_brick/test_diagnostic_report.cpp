/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "diagnostic_report.h"
#include <assert.h>
#include <stdio.h>
int main() {
    unsigned rejected=0;
    for (uint32_t i=0; i<32; ++i) {
        e38::DiagnosticReport report{}; uint32_t result=99;
        assert(e38::encodeReport(i,report));
        assert(e38::decodeReport(report,result) && result==i);
        for (unsigned j=0; j<64; ++j) {
            auto altered=report; altered.bytes[j/8]^=uint8_t(1u<<(j%8)); result=99;
            assert(!e38::decodeReport(altered,result) && result==99); ++rejected;
        }
    }
    e38::DiagnosticReport report{};
    assert(!e38::encodeReport(32,report)); assert(!e38::encodeReport(0xffffffffu,report));
    printf("32 round trips; %u single-bit corruptions rejected; 2 invalid masks rejected\n",rejected);
}
