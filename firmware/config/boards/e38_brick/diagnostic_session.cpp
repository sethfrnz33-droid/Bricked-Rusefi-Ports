/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "diagnostic_session.h"
extern "C" e38::SessionState e38_run_diagnostic_session(const e38::DiagnosticIo& io, uint16_t request, uint16_t response, unsigned budget) {
    return e38::runDiagnosticSession(io,request,response,budget);
}
