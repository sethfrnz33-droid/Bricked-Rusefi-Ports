/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
namespace e38 {
// Transport-neutral lab result; no CAN identifier or hardware access.
struct DiagnosticReport { uint8_t bytes[8]; };
inline bool encodeReport(uint32_t result, DiagnosticReport& out) {
    if (result & ~31u) return false;
    out = {{0x45, 0x33, 0x38, 1, 31, uint8_t(result), uint8_t(31u ^ result), 0}};
    for (unsigned i=0; i<7; ++i) out.bytes[7] ^= out.bytes[i];
    return true;
}
inline bool decodeReport(const DiagnosticReport& in, uint32_t& result) {
    const auto& b=in.bytes;
    if (b[0]!=0x45 || b[1]!=0x33 || b[2]!=0x38 || b[3]!=1 || b[4]!=31 || b[5]>31 || b[6]!=(31u ^ b[5])) return false;
    uint8_t check=0; for (unsigned i=0; i<7; ++i) check ^= b[i];
    if (check!=b[7]) return false;
    result=b[5]; return true;
}
}
