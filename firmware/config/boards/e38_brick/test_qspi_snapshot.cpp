/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "qspi_snapshot.h"
#include <cassert>
#include <cstdio>
struct Fake {
    unsigned reads=0;uint16_t value;
    uint16_t read16(uintptr_t a){assert(reads<3&&a==0x305018+2*reads);return uint16_t(value+reads++);}
    uint8_t read8(uintptr_t a){assert(reads>=3&&reads<5&&a==0x30501b+reads);return uint8_t(value+reads++);}
};
int main(){for(unsigned i=0;i<65536;++i){Fake f{0,uint16_t(i)};auto s=e38::snapshotQspi(f);assert(f.reads==5&&s.control0==i&&s.control1==uint16_t(i+1)&&s.control2==uint16_t(i+2)&&s.control3==uint8_t(i+3)&&s.status==uint8_t(i+4));}puts("65536 register snapshots passed");}
