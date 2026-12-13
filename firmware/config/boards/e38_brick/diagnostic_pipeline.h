/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include "diagnostic_report.h"
#include "toucan_rx.h"
#include "toucan_tx_model.h"
#include "qspi_snapshot.h"
extern "C" uint32_t e38_diag_callable();
namespace e38 {
// Laboratory integration only: supplied IO must be a simulated register bank.
// No physical register binding, flash access, or actuator commands.
enum class PipelineResult : uint8_t { Invalid, Idle, Ignored, Fault, Submitted };
template<class Can, class Spi>
PipelineResult diagnosticPipeline(Can& can, Spi& spi, unsigned rx, unsigned tx,
                                  uint16_t requestId, uint16_t responseId) {
    if(rx>=16 || tx>=16 || rx==tx || requestId>0x7ff || responseId>0x7ff || requestId==responseId)
        return PipelineResult::Invalid;
    mpc5xx::RxResult received{};
    auto status=mpc5xx::receiveMailbox(can,rx,received);
    if(status==mpc5xx::RxStatus::Empty || status==mpc5xx::RxStatus::Busy) return PipelineResult::Idle;
    if(status!=mpc5xx::RxStatus::Frame) return PipelineResult::Fault;
    const auto& f=received.frame;
    if(f.extended || f.remote || f.id!=requestId || f.length!=4 ||
       f.data[0]!=0x45 || f.data[1]!=0x33 || f.data[2]!=0x38 || (f.data[3]!=1 && f.data[3]!=2))
        return PipelineResult::Ignored;
    mpc5xx::CanFrame reply{responseId,8,false,false,{}};
    if(f.data[3]==1) {
        DiagnosticReport report{};
        if(!encodeReport(e38_diag_callable(),report)) return PipelineResult::Fault;
        for(unsigned i=0;i<8;++i) reply.data[i]=report.bytes[i];
    } else {
        const auto s=snapshotQspi(spi);
        reply.data[0]=uint8_t(s.control0>>8); reply.data[1]=uint8_t(s.control0);
        reply.data[2]=uint8_t(s.control1>>8); reply.data[3]=uint8_t(s.control1);
        reply.data[4]=uint8_t(s.control2>>8); reply.data[5]=uint8_t(s.control2);
        reply.data[6]=s.control3; reply.data[7]=s.status;
    }
    return mpc5xx::submitTxModel(can,tx,reply)==mpc5xx::TxResult::Submitted?
        PipelineResult::Submitted:PipelineResult::Fault;
}
}
