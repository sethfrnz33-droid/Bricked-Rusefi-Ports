/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "diagnostic_report.h"
extern "C" uint32_t e38_diag_callable();
// Offline adapter only. The caller supplies an eight-byte writable buffer.
extern "C" bool e38_diag_report(e38::DiagnosticReport& out) {
    return e38::encodeReport(e38_diag_callable(),out);
}
