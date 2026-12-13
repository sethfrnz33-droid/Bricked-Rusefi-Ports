/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "diagnostic_mailbox.h"
struct RegisterCallbacks {
    void* context;
    uint16_t (*read)(void*,unsigned);
    void (*write)(void*,unsigned,uint16_t);
    uint16_t read16(unsigned offset) { return read(context,offset); }
    void write16(unsigned offset,uint16_t value) { write(context,offset,value); }
};
extern "C" e38::SessionState e38_run_mailbox_session(RegisterCallbacks& registers,unsigned slot,
    bool (*send)(void*,const mpc5xx::CanFrame&),uint32_t (*test)(void*),void* context,
    uint16_t requestId,uint16_t responseId,unsigned budget) {
    if(!registers.read||!registers.write)return e38::SessionState::TransportError;
    e38::DiagnosticMailbox<RegisterCallbacks> session{registers,slot,send,test,context};
    return session.run(requestId,responseId,budget);
}
