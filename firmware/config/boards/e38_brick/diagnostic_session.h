/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include "diagnostic_report.h"
#include "toucan_frame.h"
namespace e38 {
// Independent diagnostic application. IDs and transport are injected; no ECU MMIO.
enum class SessionState : uint8_t { Ready, Finished, TransportError, BudgetExpired };
struct DiagnosticIo {
    void* context;
    int (*receive)(void*, mpc5xx::CanFrame&); // -1 error, 0 idle, 1 frame
    bool (*send)(void*, const mpc5xx::CanFrame&);
    uint32_t (*selfTest)(void*);
};
inline SessionState runDiagnosticSession(const DiagnosticIo& io, uint16_t requestId,
                                         uint16_t responseId, unsigned budget) {
    if (!io.receive || !io.send || !io.selfTest || requestId > 0x7ffu ||
        responseId > 0x7ffu || requestId == responseId) return SessionState::TransportError;
    while (budget--) {
        mpc5xx::CanFrame request{};
        const int status=io.receive(io.context, request);
        if (status==0) continue;
        if (status!=1) return SessionState::TransportError;
        if (request.extended || request.remote || request.id!=requestId || request.length!=4 ||
            request.data[0]!=0x45 || request.data[1]!=0x33 || request.data[2]!=0x38 || request.data[3]!=1) continue;
        DiagnosticReport report{};
        if (!encodeReport(io.selfTest(io.context),report)) return SessionState::TransportError;
        mpc5xx::CanFrame response{responseId,8,false,false,{}};
        for (unsigned i=0;i<8;++i) response.data[i]=report.bytes[i];
        return io.send(io.context,response)?SessionState::Finished:SessionState::TransportError;
    }
    return SessionState::BudgetExpired;
}
}
