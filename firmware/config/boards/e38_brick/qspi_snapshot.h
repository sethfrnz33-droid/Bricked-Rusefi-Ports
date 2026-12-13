/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
namespace e38 {
// MPC561 reference manual table 15-12. Configuration/status only; no queue writes.
struct QspiSnapshot { uint16_t control0,control1,control2; uint8_t control3,status; };
template<class Read> QspiSnapshot snapshotQspi(Read& r) {
    QspiSnapshot s{};
    s.control0=r.read16(0x305018); s.control1=r.read16(0x30501a);
    s.control2=r.read16(0x30501c); s.control3=r.read8(0x30501e);
    s.status=r.read8(0x30501f); return s;
}
}
