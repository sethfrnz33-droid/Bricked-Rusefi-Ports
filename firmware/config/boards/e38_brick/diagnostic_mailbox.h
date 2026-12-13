/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include "diagnostic_session.h"
#include "toucan_rx.h"
namespace e38 {
// Adapter for an independently owned, preconfigured receive mailbox.
// Register access and TX are injected; no hardware addresses or startup writes.
template<class IO> struct DiagnosticMailbox {
    IO& registers;
    unsigned slot;
    bool (*transmit)(void*, const mpc5xx::CanFrame&);
    uint32_t (*test)(void*);
    void* context;
    static int receive(void* p, mpc5xx::CanFrame& frame) {
        auto& s=*static_cast<DiagnosticMailbox*>(p);
        mpc5xx::RxResult rx{};
        switch (mpc5xx::receiveMailbox(s.registers,s.slot,rx)) {
        case mpc5xx::RxStatus::Empty:
        case mpc5xx::RxStatus::Busy: return 0;
        case mpc5xx::RxStatus::Frame: frame=rx.frame; return 1;
        default: return -1; // includes overrun: do not act on ambiguous data
        }
    }
    static bool send(void* p,const mpc5xx::CanFrame& frame) {
        auto& s=*static_cast<DiagnosticMailbox*>(p);
        return s.transmit(s.context,frame);
    }
    static uint32_t selfTest(void* p) {
        auto& s=*static_cast<DiagnosticMailbox*>(p);
        return s.test(s.context);
    }
    SessionState run(uint16_t requestId,uint16_t responseId,unsigned budget) {
        if (slot>=16 || !transmit || !test) return SessionState::TransportError;
        return runDiagnosticSession({this,receive,send,selfTest},requestId,responseId,budget);
    }
};
}
